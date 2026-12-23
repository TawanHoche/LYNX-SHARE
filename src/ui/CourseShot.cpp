// --courseshot <prefix>: the LYNX course (core/Course.h, ui/Course.h) off screen: the chapters' window, then every
// chapter from its first card to its last, each step shown ("Show me"), done ("Do it for me") and gone past. A picture
// of the main window per step, and <prefix>-checks.txt. Run it with --lang fr for the French one.

#include "engine/AudioEngine.h"
#include "ui/CoachFind.h"
#include "ui/Course.h"
#include "ui/MainComponent.h"
#include "ui/ShotShowing.h"

#if JUCE_LINUX || JUCE_WINDOWS
namespace juce::detail { bool dispatchNextMessageOnSystemQueue (bool returnIfNoPendingMessages); } // (as in Main.cpp)
#endif

namespace lynx::course
{
namespace
{
void savePng (const juce::Image& image, const juce::String& path)
{
    const juce::File file (path);
    file.deleteFile();
    juce::FileOutputStream out (file);
    juce::PNGImageFormat().writeImageToStream (image, out);
}
} // namespace

bool runCourseShot (const juce::String& prefix)
{
    const juce::ScopedValueSetter<bool> shown (ui::showingForShots(), true);
    juce::String checks;
    bool allOk = true;
    const auto line = [&checks, &prefix] (const juce::String& what) {
        checks << what << "\n";
        juce::File (prefix + "-checks.txt").replaceWithText (checks);
    };
    const auto check = [&line, &allOk] (const juce::String& what, bool ok) {
        line ((ok ? "ok   " : "FAIL ") + what);
        allOk = allOk && ok;
    };
    AudioEngine offline (false);
    MainComponent ui (offline, false);
    const auto size = juce::StringArray::fromTokens (juce::SystemStats::getEnvironmentVariable ("LYNX_SNAPSHOT_SIZE", "1600x900"), "x", "");
    ui.setSize (juce::jlimit (800, 3840, size[0].getIntValue()), juce::jlimit (450, 2160, size[1].getIntValue()));
    ui.setVisible (true);
    const auto settle = [&offline] {
        for (int k = 0; k < 4; ++k)
            offline.dispatchPendingMessages();
#if JUCE_LINUX || JUCE_WINDOWS
        for (int i = 0; i < 256 && juce::detail::dispatchNextMessageOnSystemQueue (true); ++i) {}
#endif
    };
    auto& guide = ui.getCourse();
    const auto& all = course::chapters();
    const auto only = juce::SystemStats::getEnvironmentVariable ("LYNX_COURSE_CHAPTERS", ""); // (ids, "beat,bass"; none: all)

    guide.showWindow();
    settle();
    if (auto* w = guide.windowForCheck())
        savePng (w->createComponentSnapshot (w->getLocalBounds(), true, 1.0f), prefix + "-window.png");
    check ("the window opens", guide.windowForCheck() != nullptr);
    for (int c = 0; c < (int) all.size(); ++c)
    {
        const auto& chapter = all[(std::size_t) c];
        if (only.isNotEmpty() && ! juce::StringArray::fromTokens (only, ",", "").contains (chapter.id))
            continue;
        offline.markSaved(); // (nobody answers the question about unsaved changes here)
        guide.startChapter (c);
        settle();
        check (juce::String (chapter.id) + ": starts", guide.cardShowing() && guide.progress().chapter() == c && guide.progress().step() == 0);
        if (! guide.cardShowing() || guide.progress().chapter() != c)
            continue;
        for (int s = 0; s < (int) chapter.steps.size(); ++s)
        {
            const auto& step = chapter.steps[(std::size_t) s];
            const auto id = juce::String (chapter.id) + "/" + step.id;
            check (id + ": its card shows", guide.progress().step() == s);
            const auto before = guide.progress().isDoneNow (c, s);
            if (*step.open != 0 && ! before)
            {
                guide.click ("show");
                settle();
            }
            guide.tickForCheck();
            settle();
            auto* card = guide.cardForCheck();
            const auto spot = card != nullptr ? ui.getLocalArea (card, card->getLocalBounds()) : juce::Rectangle<int>();
            check (id + ": the card is whole in the window", ! spot.isEmpty() && ui.getLocalBounds().contains (spot));
            const auto ring = guide.ringForCheck();
            if (*step.target != 0)
                line ((ring.isEmpty() ? "none " : "ring ") + id + ": " + step.target + " " + ring.toString() + (ring.intersects (spot) ? " UNDER THE CARD" : ""));
            const auto name = juce::String (c + 1).paddedLeft ('0', 2) + "-" + juce::String (s + 1).paddedLeft ('0', 2) + "-" + step.id;
            savePng (ui.createComponentSnapshot (ui.getLocalBounds(), true, 1.0f), prefix + "-" + name + ".png");
            // a step that waits for a key gets it (playing is not checked: no audio here)
            for (const auto& what : juce::StringArray::fromTokens (step.app, "|", ""))
                if (what.startsWith ("action:") && ! step.exam && ! guide.progress().isDoneNow (c, s))
                {
                    ui.runActionForSnapshot (what.fromFirstOccurrenceOf (":", false, false).toStdString());
                    guide.tickForCheck();
                    settle();
                }
            if (auto* palette = coach::findShowingIn (ui, [] (juce::Component& p) { return p.getComponentID() == "palette"; }, {}))
                palette->keyPressed (juce::KeyPress (juce::KeyPress::escapeKey)); // (it would cover the next pictures)
            if (step.kind == course::Kind::app && *step.open != 0 && ! step.exam && juce::String (step.app) != "playing")
                check (id + ": seen in the app", guide.progress().isDoneNow (c, s));
            if (step.edit != nullptr && ! before)
            {
                guide.click ("do");
                settle();
                check (id + ": done for me", guide.progress().isDoneNow (c, s));
            }
            guide.click ("next");
            settle();
        }
        check (juce::String (chapter.id) + ": ends", guide.progress().atEnd());
        savePng (ui.createComponentSnapshot (ui.getLocalBounds(), true, 1.0f), prefix + "-" + juce::String (c + 1).paddedLeft ('0', 2) + "-99-end.png");
    }
    guide.close();
    settle();
    check ("the card closes", ! guide.cardShowing());
    return allOk;
}
} // namespace lynx::course
