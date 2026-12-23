#include "ui/Course.h"

#include "core/FirstSongTour.h"
#include "core/KeyMap.h"
#include "engine/SafeText.h"
#include "engine/SafeWrite.h"
#include "platform/Paths.h"
#include "ui/CoachFind.h"
#include "ui/I18n.h"
#include "ui/NativeChild.h"
#include "ui/Theme.h"
#include "ui/ToolWindow.h"

#include <array>
#include <optional>
#include <tuple>

namespace lynx::course
{
namespace
{
constexpr const char* layerId = "course.layer";
constexpr const char* cardId = "course.card";
constexpr const char* windowKey = "course";
constexpr const char* drillKey = "course-drill";

juce::String utf8 (const char* t) { return utf8text::toJuce (t); }
juce::String say (const Text& t) { return utf8 (t.in (Guide::french())); }
juce::String say (const char* en, const char* fr) { return utf8 (Guide::french() ? fr : en); }

void styleButton (juce::TextButton& b, bool primary)
{
    b.setColour (juce::TextButton::buttonColourId, primary ? theme::colour::accent : theme::colour::bg4);
    b.setColour (juce::TextButton::buttonOnColourId, primary ? theme::colour::accentPressed : theme::colour::bg6);
    b.setColour (juce::TextButton::textColourOffId, primary ? theme::colour::onAccent : theme::colour::textPrimary);
}

int buttonWidth (juce::TextButton& b, int height)
{
    return juce::roundToInt (juce::GlyphArrangement::getStringWidth (b.getLookAndFeel().getTextButtonFont (b, height), b.getButtonText())) + 26;
}

// A command as a sentence shows it: in the interface's language, without the menu's dots or a value's place
juce::String commandName (const juce::String& english)
{
    auto name = tr (english).replace (" ({0})", "").trimEnd();
    while (name.endsWithChar ('.') || name.endsWith (juce::String::charToString ((juce::juce_wchar) 0x2026)))
        name = name.dropLastCharacters (1);
    return name;
}

juce::String actionName (const std::string& id)
{
    const auto* a = keys::findAction (id);
    return a != nullptr ? tr (a->description) : juce::String();
}

// A step's text: [[command]] in bold, {{action}} as the user's own key (its name when it has none)
juce::AttributedString format (const juce::String& text, const std::function<juce::String (const std::string&)>& keysOf)
{
    juce::AttributedString out;
    out.setWordWrap (juce::AttributedString::byWord);
    out.setLineSpacing (3.0f);
    const auto plain = theme::font (theme::type::body), bold = theme::font (theme::type::body, true);
    auto rest = text;
    while (rest.isNotEmpty())
    {
        const auto ui = rest.indexOf ("[["), key = rest.indexOf ("{{");
        const auto at = ui < 0 ? key : key < 0 ? ui : juce::jmin (ui, key);
        if (at < 0)
        {
            out.append (rest, plain, theme::colour::textSecondary);
            break;
        }
        out.append (rest.substring (0, at), plain, theme::colour::textSecondary);
        const auto end = rest.indexOf (at, at == ui ? "]]" : "}}");
        if (end < 0)
            break;
        const auto inside = rest.substring (at + 2, end);
        if (at == ui)
            out.append (commandName (inside), bold, theme::colour::textPrimary);
        else
        {
            const auto shown = keysOf ? keysOf (inside.toStdString()) : juce::String();
            out.append (shown.isNotEmpty() ? shown : juce::String::charToString (0xab) + " " + actionName (inside.toStdString()) + " " + juce::String::charToString (0xbb),
                        bold, theme::colour::accent);
        }
        rest = rest.substring (end + 2);
    }
    return out;
}
} // namespace

// --- the ring ---------------------------------------------------------------------------------------------------------------
// No dimming: the card stays for hours while the user works
class Guide::Layer final : public juce::Component
{
public:
    Layer()
    {
        setComponentID (layerId);
        setInterceptsMouseClicks (false, false);
        setWantsKeyboardFocus (false);
        setAlwaysOnTop (true);
    }
    void setRing (juce::Rectangle<int> r)
    {
        if (r != ring)
        {
            ring = r;
            repaint();
        }
    }
    juce::Rectangle<int> getRing() const noexcept { return ring; }
    void paint (juce::Graphics& g) override
    {
        if (ring.isEmpty())
            return;
        const auto r = ring.toFloat().expanded (3.0f).getIntersection (getLocalBounds().toFloat().reduced (2.0f));
        for (int i = 2; i >= 1; --i)
        {
            g.setColour (theme::colour::accent.withAlpha (0.12f * (float) (3 - i)));
            g.drawRoundedRectangle (r.expanded (2.0f * (float) i), theme::radius::lg + 2.0f * (float) i, 2.0f);
        }
        g.setColour (theme::colour::accent);
        g.drawRoundedRectangle (r, theme::radius::lg, 2.0f);
    }

private:
    juce::Rectangle<int> ring;
};

// --- the step card ------------------------------------------------------------------------------------------------------------
class Guide::Card final : public juce::Component,
                          private juce::Timer
{
public:
    static constexpr int width = 440;

    explicit Card (Guide& g) : owner (g)
    {
        setComponentID (cardId);
        setAlwaysOnTop (true);
        setWantsKeyboardFocus (false);
        setMouseClickGrabsKeyboardFocus (false);
        closeButton.setButtonText (juce::String::charToString (0xd7));
        closeButton.setTooltip (say ("Close. Help > LYNX course continues from here.", "Fermer. Aide > Parcours LYNX reprend ici."));
        for (const auto& [b, name, text] : { std::tuple { &closeButton, "close", juce::String::charToString (0xd7) },
                                       { &backButton, "back", say ("Back", "Retour") },
                                       { &showButton, "show", say ("Show me", "Montrer") },
                                       { &doButton, "do", say ("Do it for me", "Faites-le pour moi") },
                                       { &nextButton, "next", juce::String() },
                                       { &chaptersButton, "chapters", say ("All chapters", "Tous les chapitres") },
                                       { &drillButton, "drill", say ("Shortcut drill", "Exercice de raccourcis") },
                                       { &nextChapterButton, "nextChapter", say ("Next chapter", "Chapitre suivant") } })
        {
            b->setComponentID (juce::String ("course.") + name);
            b->setButtonText (text);
            b->setWantsKeyboardFocus (false);
            styleButton (*b, b == &nextButton || b == &nextChapterButton);
            b->onClick = [this, id = juce::String (name)] { owner.click (id); };
            addChildComponent (*b);
        }
        closeButton.setVisible (true);
        doButton.setTooltip (say ("The course does this step in the song; one undo takes it back", "Le parcours fait cette étape dans le morceau ; une annulation la retire"));
        setMouseCursor (juce::MouseCursor::DraggingHandCursor);
        for (auto* c : getChildren())
            c->setMouseCursor (juce::MouseCursor::NormalCursor);
    }

    void show (const Machine& m)
    {
        const auto& chapter = chapters()[(std::size_t) juce::jmax (0, m.chapter())];
        const auto* step = m.current();
        const auto end = step == nullptr;
        const auto done = ! end && m.isDoneNow (m.chapter(), m.step());
        count = (int) chapter.steps.size();
        index = m.step();
        stepDone = done;
        heading = (juce::String (m.chapter() + 1) + ". " + say (chapter.title));
        counter = end ? juce::String() : say ("{0} of {1}", "{0} sur {1}").replace ("{0}", juce::String (index + 1)).replace ("{1}", juce::String (count));
        const auto last = m.chapter() + 1 >= (int) chapters().size();
        if (end)
        {
            const auto checked = m.doneIn (m.chapter());
            const auto whole = say ("{0} of {1} steps done.", "{0} étapes faites sur {1}.").replace ("{0}", juce::String (checked)).replace ("{1}", juce::String (count));
            title = last && checked == count ? say ("You know LYNX", "Vous connaissez LYNX") : say ("Chapter finished", "Chapitre terminé");
            body = format (whole + " "
                               + (last ? say ("The course stays here whenever you want to go over a chapter. The next song is yours.",
                                              "Le parcours reste ici pour revoir un chapitre quand vous voulez. Le prochain morceau est à vous.")
                                  : checked < count ? say ("You can go back to the ones you skipped at any time. Next: ", "Vous pourrez revenir à celles que vous avez passées. Ensuite : ")
                                                          + say (chapters()[(std::size_t) m.chapter() + 1].title) + "."
                                                    : say ("Next: ", "Ensuite : ") + say (chapters()[(std::size_t) m.chapter() + 1].title) + "."),
                           owner.host.keys);
        }
        else
        {
            title = say (step->title);
            body = format (say (step->text), owner.host.keys);
        }
        const auto open = juce::String (end ? "" : step->open);
        backButton.setVisible (true);
        backButton.setEnabled (index > 0);
        showButton.setVisible (! end && ! step->exam && open.isNotEmpty());
        doButton.setVisible (! end && ! step->exam && ! done && step->edit != nullptr);
        nextButton.setVisible (! end);
        nextButton.setButtonText (done ? say ("Next", "Suivant") : end || step->kind == Kind::song || step->exam ? say ("Skip", "Passer") : say ("Done, next", "Fait, suivant"));
        chaptersButton.setVisible (end);
        drillButton.setVisible (end && ! drillActions (m.chapter()).empty());
        nextChapterButton.setVisible (end && ! last);

        layout.createLayout (body, (float) (width - 40));
        setSize (width, 108 + juce::roundToInt (std::ceil (layout.getHeight())) + 48);
        setTitle (title);
        setDescription (body.getText());
        resized();
        repaint();
    }

    void follow (bool on)
    {
        if (on)
            startTimer (250);
        else
            stopTimer();
    }

    bool solidBackdrop = false; // an attached child window without per-pixel transparency (Linux): its corners are filled
    std::optional<juce::Point<int>> dragged; // where the user put it, in the main window

    juce::TextButton* button (const juce::String& name) { return dynamic_cast<juce::TextButton*> (findChildWithID ("course." + name)); }

    void paint (juce::Graphics& g) override
    {
        if (solidBackdrop)
            g.fillAll (theme::colour::bg1);
        const auto r = getLocalBounds().toFloat().reduced (2.0f);
        g.setColour (juce::Colours::black.withAlpha (0.4f));
        g.fillRoundedRectangle (r.translated (0.0f, 3.0f), theme::radius::lg + 1.0f);
        g.setColour (theme::colour::bg2);
        g.fillRoundedRectangle (r, theme::radius::lg);
        g.setColour (stepDone ? theme::colour::ledOn : theme::colour::accent.withAlpha (theme::alpha::bold));
        g.drawRoundedRectangle (r.reduced (0.5f), theme::radius::lg, 1.2f);

        auto area = getLocalBounds().reduced (20, 14);
        auto top = area.removeFromTop (18).withTrimmedRight (26);
        g.setFont (theme::font (theme::type::small, true));
        g.setColour (theme::colour::textSecondary);
        g.drawText (counter, top, juce::Justification::centredRight, false);
        g.setColour (theme::colour::accent);
        g.drawText (heading, top.withTrimmedRight (70), juce::Justification::centredLeft, true);
        const auto bar = area.removeFromTop (10).withTrimmedTop (5).toFloat();
        const auto seg = (bar.getWidth() - 4.0f * (float) (count - 1)) / (float) juce::jmax (1, count);
        const auto c = owner.machine.chapter();
        for (int i = 0; i < count; ++i)
        {
            g.setColour (owner.machine.isDone (c, i) ? theme::colour::accent : i == index ? theme::colour::accent.withAlpha (theme::alpha::line) : theme::colour::bg5);
            g.fillRoundedRectangle (bar.getX() + (float) i * (seg + 4.0f), bar.getY(), seg, 3.0f, 1.5f);
        }
        area.removeFromTop (10);
        auto titleRow = area.removeFromTop (26);
        if (stepDone)
        {
            const auto text = juce::String::charToString (0x2713) + " " + say ("Done", "Fait");
            g.setColour (theme::colour::ledOn);
            g.setFont (theme::font (theme::type::small, true));
            g.drawText (text, titleRow.removeFromRight (56), juce::Justification::centredRight, false);
        }
        g.setColour (theme::colour::textPrimary);
        g.setFont (theme::font (theme::type::title, true));
        g.drawFittedText (title, titleRow, juce::Justification::centredLeft, 1, 1.0f);
        area.removeFromTop (6);
        layout.draw (g, area.toFloat().withWidth ((float) (width - 40)));
    }

    void resized() override
    {
        closeButton.setBounds (getWidth() - 36, 10, 24, 24);
        auto row = getLocalBounds().reduced (18, 14).removeFromBottom (30);
        const auto right = [&row] (juce::TextButton& b) {
            if (b.isVisible())
            {
                b.setBounds (row.removeFromRight (buttonWidth (b, 30)));
                row.removeFromRight (6);
            }
        };
        right (nextButton);
        right (nextChapterButton);
        right (doButton);
        right (showButton);
        right (drillButton);
        right (chaptersButton);
        backButton.setBounds (row.removeFromLeft (juce::jmin (row.getWidth(), buttonWidth (backButton, 30))));
    }

    void mouseDown (const juce::MouseEvent& e) override { grab = e.getScreenPosition(); from = boundsInWindow().getPosition(); }
    void mouseDrag (const juce::MouseEvent& e) override
    {
        dragged = from + (e.getScreenPosition() - grab);
        owner.place();
    }

private:
    juce::Rectangle<int> boundsInWindow()
    {
        auto* w = owner.host.window ? owner.host.window() : nullptr;
        return w != nullptr ? nativechild::boundsIn (*this, *w) : getBounds();
    }
    void timerCallback() override { owner.tick(); }

    Guide& owner;
    int count = 1, index = 0;
    bool stepDone = false;
    juce::String heading, counter, title;
    juce::AttributedString body;
    juce::TextLayout layout;
    juce::Point<int> grab, from;
    juce::TextButton closeButton, backButton, showButton, doButton, nextButton, chaptersButton, drillButton, nextChapterButton;
};

// --- the window: parts and chapters -------------------------------------------------------------------------------------------
class Guide::Window final : public juce::Component
{
public:
    explicit Window (Guide& g) : owner (g)
    {
        continueButton.setComponentID ("course.continue");
        continueButton.onClick = [this] { owner.resume(); };
        styleButton (continueButton, true);
        addAndMakeVisible (continueButton);
        for (int i = 0; i < (int) chapters().size(); ++i)
        {
            auto* row = rows.add (new Row (*this, i));
            row->onClick = [this, i] { owner.startChapter (i); };
            list.addAndMakeVisible (row);
        }
        view.setViewedComponent (&list, false);
        view.setScrollBarsShown (true, false);
        addAndMakeVisible (view);
        setSize (640, 680); // (last: it lays out the rows)
        refresh();
    }

    void refresh()
    {
        const auto& m = owner.machine;
        continueButton.setVisible (true);
        const auto c = m.chapter();
        continueButton.setButtonText (c < 0 ? say ("Start the course", "Commencer le parcours")
                                            : say ("Continue: ", "Continuer : ") + juce::String (c + 1) + ". " + say (chapters()[(std::size_t) c].title));
        for (auto* r : rows)
            r->repaint();
        repaint();
    }

    void paint (juce::Graphics& g) override
    {
        g.fillAll (theme::colour::bg2);
        auto area = getLocalBounds().reduced (20, 16);
        g.setColour (theme::colour::textPrimary);
        g.setFont (theme::font (theme::type::title, true));
        g.drawText (say ("Learn LYNX by making music", "Apprendre LYNX en faisant de la musique"), area.removeFromTop (24), juce::Justification::centredLeft, true);
        g.setColour (theme::colour::textSecondary);
        g.setFont (theme::font (theme::type::body));
        const auto done = owner.machine.doneCount();
        g.drawText (say ("{0} chapters, {1} steps, about {2} hours at your own pace. {3} done.", "{0} chapitres, {1} étapes, environ {2} heures à votre rythme. {3} faites.")
                        .replace ("{0}", juce::String ((int) chapters().size()))
                        .replace ("{1}", juce::String (stepCount()))
                        .replace ("{2}", juce::String (juce::roundToInt (minutesTotal() / 60.0)))
                        .replace ("{3}", juce::String (done)),
                    area.removeFromTop (22), juce::Justification::centredLeft, true);
        const auto bar = area.removeFromTop (12).withTrimmedTop (5).withHeight (4).toFloat();
        g.setColour (theme::colour::bg5);
        g.fillRoundedRectangle (bar, 2.0f);
        g.setColour (theme::colour::accent);
        g.fillRoundedRectangle (bar.withWidth (bar.getWidth() * (float) done / (float) juce::jmax (1, stepCount())), 2.0f);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (20, 16);
        area.removeFromTop (70);
        continueButton.setBounds (area.removeFromTop (34));
        area.removeFromTop (10);
        view.setBounds (area);
        const auto w = area.getWidth() - view.getScrollBarThickness() - 4;
        int y = 0, part = -1;
        for (int i = 0; i < rows.size(); ++i)
        {
            if (chapters()[(std::size_t) i].part != part)
            {
                part = chapters()[(std::size_t) i].part;
                y += part > 0 ? 14 : 0;
                list.partY[(std::size_t) part] = y;
                y += PartList::headerHeight;
            }
            rows[i]->setBounds (0, y, w, 50);
            y += 54;
        }
        list.setSize (w, y);
    }

private:
    struct PartList final : public juce::Component
    {
        static constexpr int headerHeight = 48;
        std::array<int, partCount> partY {};
        void paint (juce::Graphics& g) override
        {
            for (int p = 0; p < partCount; ++p)
            {
                auto area = juce::Rectangle<int> (0, partY[(std::size_t) p], getWidth(), headerHeight - 6);
                g.setColour (theme::colour::accent);
                g.setFont (theme::font (theme::type::body, true));
                g.drawText (say ("Part ", "Partie ") + juce::String (p + 1) + ". " + say (partTitle (p)), area.removeFromTop (22), juce::Justification::centredLeft, true);
                g.setColour (theme::colour::textSecondary);
                g.setFont (theme::font (theme::type::small));
                g.drawText (say (partSummary (p)), area, juce::Justification::centredLeft, true);
            }
        }
    };

    struct Row final : public juce::Button
    {
        Row (Window& w, int i) : juce::Button (say (chapters()[(std::size_t) i].title)), window (w), chapter (i)
        {
            setComponentID ("course.chapter." + juce::String (chapters()[(std::size_t) i].id));
            setMouseCursor (juce::MouseCursor::PointingHandCursor);
            setTooltip (say (chapters()[(std::size_t) i].summary));
        }
        void paintButton (juce::Graphics& g, bool over, bool) override
        {
            const auto& c = chapters()[(std::size_t) chapter];
            const auto& m = window.owner.machine;
            const auto done = m.doneIn (chapter), all = (int) c.steps.size();
            g.setColour (over ? theme::colour::bg4 : theme::colour::bg3);
            g.fillRoundedRectangle (getLocalBounds().toFloat(), theme::radius::lg);
            if (hasKeyboardFocus (false) || m.chapter() == chapter)
            {
                g.setColour (theme::colour::accent.withAlpha (hasKeyboardFocus (false) ? 1.0f : 0.5f));
                g.drawRoundedRectangle (getLocalBounds().toFloat().reduced (0.5f), theme::radius::lg, 1.0f);
            }
            auto area = getLocalBounds().reduced (12, 6);
            g.setFont (theme::font (theme::type::title, true));
            g.setColour (done == all ? theme::colour::ledOn : theme::colour::textSecondary);
            g.drawText (done == all ? juce::String::charToString (0x2713) : juce::String (chapter + 1), area.removeFromLeft (34), juce::Justification::centredLeft, false);
            auto right = area.removeFromRight (90);
            g.setFont (theme::font (theme::type::small));
            g.setColour (theme::colour::textSecondary);
            g.drawText (juce::String (c.minutes) + " min", right.removeFromTop (right.getHeight() / 2), juce::Justification::centredRight, false);
            g.drawText (juce::String (done) + " / " + juce::String (all), right, juce::Justification::centredRight, false);
            g.setColour (theme::colour::textPrimary);
            g.setFont (theme::font (theme::type::body, true));
            g.drawText (say (c.title), area.removeFromTop (area.getHeight() / 2), juce::Justification::centredLeft, true);
            g.setColour (theme::colour::textSecondary);
            g.setFont (theme::font (theme::type::small));
            g.drawText (say (c.summary), area, juce::Justification::centredLeft, true);
        }
        Window& window;
        int chapter;
    };

    Guide& owner;
    juce::TextButton continueButton;
    PartList list;
    juce::OwnedArray<Row> rows;
    juce::Viewport view;
};

// --- the shortcut drill ---------------------------------------------------------------------------------------------------------
class Guide::Drill final : public juce::Component
{
public:
    Drill (int chapter, std::function<bool (const std::string&, const juce::KeyPress&)> isKey, std::function<juce::String (const std::string&)> keysOf)
        : matches (std::move (isKey)), keyText (std::move (keysOf))
    {
        for (const auto& id : drillActions (chapter))
            if (keyText (id).isNotEmpty() && actionName (id).isNotEmpty()) // (an action the user left without a key is not asked)
                actions.push_back (id);
        setWantsKeyboardFocus (true);
        setSize (460, 220);
        skip.setButtonText (say ("Show the answer", "Voir la réponse"));
        skip.setWantsKeyboardFocus (false);
        styleButton (skip, false);
        skip.onClick = [this] {
            revealed = true;
            repaint();
            grabKeyboardFocus();
        };
        addAndMakeVisible (skip);
        focusOnOpen (*this);
    }

    bool keyPressed (const juce::KeyPress& key) override
    {
        if (at >= actions.size() || key.isKeyCode (juce::KeyPress::escapeKey))
            return false; // (Esc closes the window)
        if (matches (actions[at], key))
        {
            right += revealed || missed ? 0 : 1;
            revealed = missed = false;
            ++at;
            skip.setVisible (at < actions.size());
        }
        else
            missed = true;
        repaint();
        return true;
    }

    void paint (juce::Graphics& g) override
    {
        g.fillAll (theme::colour::bg2);
        auto area = getLocalBounds().reduced (24, 20);
        const auto over = at >= actions.size();
        g.setColour (theme::colour::textSecondary);
        g.setFont (theme::font (theme::type::small, true));
        g.drawText (over ? juce::String() : juce::String ((int) at + 1) + " / " + juce::String ((int) actions.size()), area.removeFromTop (18), juce::Justification::centred, false);
        g.setColour (theme::colour::textPrimary);
        g.setFont (theme::font (theme::type::title, true));
        g.drawFittedText (over ? say ("{0} of {1} at the first try", "{0} sur {1} du premier coup").replace ("{0}", juce::String (right)).replace ("{1}", juce::String ((int) actions.size()))
                               : actionName (actions[at]),
                          area.removeFromTop (64), juce::Justification::centred, 2, 1.0f);
        g.setFont (theme::font (theme::type::body));
        g.setColour (revealed ? theme::colour::accent : theme::colour::textSecondary);
        g.drawFittedText (over       ? say ("Do it again tomorrow: that is how keys stay in the hands.", "Refaites-le demain : c'est ainsi que les touches restent dans les doigts.")
                          : revealed ? keyText (actions[at])
                          : missed   ? say ("Not that one. Try again.", "Ce n'est pas celle-là. Essayez encore.")
                                     : say ("Press its keys.", "Appuyez sur ses touches."),
                          area.removeFromTop (40), juce::Justification::centred, 2, 1.0f);
    }
    void resized() override { skip.setBounds (getLocalBounds().removeFromBottom (56).withSizeKeepingCentre (buttonWidth (skip, 30), 30)); }

private:
    std::vector<std::string> actions;
    std::function<bool (const std::string&, const juce::KeyPress&)> matches;
    std::function<juce::String (const std::string&)> keyText;
    std::size_t at = 0;
    int right = 0;
    bool revealed = false, missed = false;
    juce::TextButton skip;
};

// --- the guide --------------------------------------------------------------------------------------------------------------------
Guide::Guide (Host h, bool keep) : host (std::move (h)), persistent (keep)
{
    if (persistent && stateFile().existsAsFile())
        machine = Machine (parse (stateFile().loadFileAsString().toStdString()));
}

Guide::~Guide()
{
    for (auto* c : { (juce::Component*) card.get(), (juce::Component*) layer.get() })
        if (c != nullptr)
            coach::removeFromWindow (*c);
    closeToolWindow (windowKey); // (its content refers to this guide)
}

juce::File Guide::stateFile() { return platform::settingsFile ("course.txt"); }
bool Guide::french() { return i18n::current() == "fr"; }
juce::String Guide::menuText() { return say ("LYNX course...", "Parcours LYNX..."); }

void Guide::save()
{
    if (persistent)
        safewrite::replaceWithText (stateFile(), juce::String (serialize (machine.state())));
}

EditContext Guide::context() const
{
    const auto file = platform::settingsFile ("course-chord.wav");
    if (! file.existsAsFile())
    {
        const auto wav = sampleWav();
        file.replaceWithData (wav.data(), wav.size());
    }
    return { file.getFullPathName().toStdString(), french() };
}

void Guide::showWindow()
{
    auto content = std::make_unique<Window> (*this);
    windowContent = content.get();
    openToolWindow (std::move (content), menuText().upToFirstOccurrenceOf ("...", false, false), windowKey);
}

void Guide::startChapter (int chapter)
{
    if (! juce::isPositiveAndBelow (chapter, (int) chapters().size()))
        return;
    const auto& c = chapters()[(std::size_t) chapter];
    const auto open = [this, chapter] { go (chapter, 0); };
    // the course's song goes on from one chapter to the next; anywhere else, the song this chapter starts from
    const auto follows = isCourseSong (host.song()) && machine.state().ended.count (c.id) == 0
                         && (chapter == 0 || machine.state().ended.count (chapters()[(std::size_t) chapter - 1].id) > 0);
    if (c.project == Project::own || (c.project == Project::course && follows))
        open();
    else if (c.project == Project::fresh)
        host.replace ([] { return emptySong(); }, open);
    else
        host.replace ([this, chapter] { return songBefore (chapter, context()); }, open);
}

void Guide::resume()
{
    if (machine.chapter() < 0)
        startChapter (0);
    else
        go (machine.chapter(), machine.step());
}

void Guide::go (int chapter, int step)
{
    closeToolWindow (windowKey);
    if (step == 0 && host.layout() != "pattern")
        host.open ("layout:pattern"); // (every chapter starts from the course's layout)
    machine.start (chapter, host.song(), step);
    stepEntered();
}

void Guide::stepEntered()
{
    ran.clear();
    const auto* step = machine.current();
    if (step != nullptr)
    {
        // the panel the step works in, when it is hidden: the user should not have to look for it
        const std::string open = step->open;
        if (! step->exam && step->kind != Kind::app && open.rfind ("panel:", 0) == 0 && host.locate (step->target) == nullptr)
            host.open (open);
        machine.observe (host.song());
    }
    save();
    refresh();
}

void Guide::refresh()
{
    auto* window = host.window();
    if (window == nullptr)
        return;
    const auto isNew = card == nullptr;
    if (isNew)
    {
        card = std::make_unique<Card> (*this);
        layer = std::make_unique<Layer>();
    }
    card->show (machine);
    if (coach::asNativeWindows (*window))
    {
        const auto blends = nativechild::supportsFloaters();
        if (! (blends && coach::attachFloater (*layer, *window, window->getLocalBounds(), true)) && layer->getParentComponent() != window)
            window->addAndMakeVisible (*layer);
        card->solidBackdrop = ! blends;
        if (! coach::attachFloater (*card, *window, card->getBounds(), false) && card->getParentComponent() != window)
        {
            card->solidBackdrop = false;
            window->addAndMakeVisible (*card);
        }
        nativechild::raiseOverlays();
    }
    else
    {
        window->addAndMakeVisible (*layer);
        window->addAndMakeVisible (*card);
    }
    layer->setVisible (true);
    card->setVisible (true);
    layer->toFront (false);
    card->toFront (false);
    nativechild::keepFloatersInFront();
    card->follow (true);
    place();
    if (auto* w = dynamic_cast<Window*> (windowContent.getComponent()))
        w->refresh();
}

void Guide::place()
{
    auto* window = host.window();
    if (window == nullptr || card == nullptr)
        return;
    const auto all = window->getLocalBounds();
    const auto* step = machine.current();
    juce::Rectangle<int> ring;
    if (step != nullptr && ! step->exam)
        if (auto* control = host.locate (step->target))
            if (auto* top = control->getTopLevelComponent(); top == window->getTopLevelComponent() || (top != nullptr && nativechild::isAttached (*top)))
                ring = coach::areaIn (*window, *control).getIntersection (all); // (a separate window is its own mark)
    if (nativechild::boundsIn (*layer, *window) != all)
        nativechild::place (*layer, *window, all);
    layer->setRing (ring);

    const auto w = card->getWidth(), h = card->getHeight();
    auto spot = juce::Rectangle<int> (all.getRight() - w - 24, all.getBottom() - h - 40, w, h);
    if (card->dragged)
        spot.setPosition (*card->dragged);
    else if (! ring.isEmpty())
    {
        const auto box = [] (juce::Rectangle<int> r) { return tour::Box { r.getX(), r.getY(), r.getWidth(), r.getHeight() }; };
        if (const auto beside = tour::placeCard (box (ring.expanded (6)), box (all.reduced (12)), w, h, 14); beside.side != tour::Side::none)
            spot = { beside.card.x, beside.card.y, beside.card.w, beside.card.h };
    }
    spot = spot.constrainedWithin (all);
    if (nativechild::boundsIn (*card, *window) != spot)
        nativechild::place (*card, *window, spot);
}

void Guide::tick()
{
    if (! cardShowing())
        return;
    if (const auto* step = machine.current(); step != nullptr && step->kind == Kind::app && ! machine.isDoneNow (machine.chapter(), machine.step()))
    {
        const auto shows = [this] (const juce::String& what) {
            const auto value = what.fromFirstOccurrenceOf (":", false, false).toStdString();
            if (what.startsWith ("shown:"))
                return host.locate (value) != nullptr;
            if (what.startsWith ("action:"))
                return ran.count (value) > 0;
            if (what.startsWith ("layout:"))
                return host.layout() == value;
            return what == "playing" && host.playing();
        };
        for (const auto& what : juce::StringArray::fromTokens (step->app, "|", ""))
            if (shows (what) && machine.appShows (step->id))
            {
                save();
                refresh();
                return;
            }
    }
    place();
}

void Guide::songChanged()
{
    if (cardShowing() && machine.observe (host.song()))
    {
        save();
        refresh();
    }
}

void Guide::actionRan (const std::string& id)
{
    if (cardShowing())
        ran.insert (id);
}

void Guide::close()
{
    machine.pause();
    save();
    if (card != nullptr)
    {
        card->follow (false);
        coach::removeFromWindow (*card);
        coach::removeFromWindow (*layer);
    }
}

bool Guide::cardShowing() const { return machine.isRunning() && card != nullptr && card->isVisible(); }

void Guide::click (const juce::String& button)
{
    const auto* step = machine.current();
    if (button == "close")
        close();
    else if (button == "chapters")
        showWindow();
    else if (button == "drill")
        openToolWindow (std::make_unique<Drill> (machine.chapter(), host.isKeyOf, host.keys), say ("Shortcut drill", "Exercice de raccourcis"), drillKey);
    else if (button == "nextChapter")
        startChapter (machine.chapter() + 1);
    else if (button == "next" || button == "back")
    {
        if (button == "next")
            machine.next (host.song());
        else
            machine.back (host.song());
        stepEntered();
    }
    else if (button == "show" && step != nullptr)
        host.open (step->open);
    else if (button == "do" && step != nullptr && step->edit != nullptr)
    {
        const auto x = context();
        const auto channels = host.song().channels.size();
        host.edit ([edit = step->edit, &x] (Song& s) { edit (s, x); });
        if (const auto now = host.song().channels.size(); now > channels)
            host.selectChannel ((int) now - 1); // (as adding it by hand does: the Piano roll shows it)
        songChanged(); // (the change message comes later; the card answers the click now)
    }
}

juce::Component* Guide::cardForCheck() const { return card.get(); }
juce::Component* Guide::windowForCheck() const { return windowContent.getComponent(); }
juce::Rectangle<int> Guide::ringForCheck() const { return layer != nullptr ? layer->getRing() : juce::Rectangle<int>(); }
} // namespace lynx::course
