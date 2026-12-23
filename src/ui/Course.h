#pragma once

// The LYNX course's window and step card (core/Course.h has the chapters and the state).
//
//  - The window (Help > LYNX course...): the three parts, every chapter with its progress, and Continue. A click on a
//    chapter starts it, in the project it needs.
//  - The step card floats over the main window while the user works: what to do and why, with Show me (opens the place) and
//    Do it for me (one undo step). A ring marks the control. A step checks itself off when the song or the window shows it.
//    The card can be dragged out of the way; it takes no key and no click but its own.
//  - The shortcut drill: at the end of a chapter, the keys it taught, asked one by one in a small window.

#include <functional>
#include <memory>
#include <set>
#include <string>

#include <juce_gui_basics/juce_gui_basics.h>

#include "core/Course.h"

namespace lynx::course
{
struct Host
{
    std::function<juce::Component*()> window;                                  // the main window's content
    std::function<const Song&()> song;
    std::function<void (const std::function<void (Song&)>&)> edit;             // one undo step
    std::function<void (int)> selectChannel;
    std::function<void (std::function<Song()>, std::function<void()>)> replace; // asks about unsaved changes, opens the song, then calls back
    std::function<void (const std::string&)> open;                             // Step::open
    std::function<juce::Component* (const std::string&)> locate;               // a target's control on screen (null: none)
    std::function<std::string()> layout;                                       // "pattern", "clipLaunch", "simple"
    std::function<bool()> playing;
    std::function<juce::String (const std::string&)> keys;                     // a key-map action's keys as shown ("" = none)
    std::function<bool (const std::string&, const juce::KeyPress&)> isKeyOf;   // the drill: this key runs that action
};

class Guide
{
public:
    // `persistent`: the state is read from and written to the settings folder (false: snapshots, tests)
    Guide (Host host, bool persistent);
    ~Guide();
    Guide (const Guide&) = delete;
    Guide& operator= (const Guide&) = delete;

    static juce::File stateFile();
    static bool french();
    static juce::String menuText(); // the Help menu's entry

    void showWindow();
    void startChapter (int chapter); // from the window: loads the song the chapter needs when it is not the one open
    void resume();                   // Continue
    void close();                    // hides the card; Continue brings it back
    bool cardShowing() const;

    void songChanged();                       // the main window's change listener
    void actionRan (const std::string& id);   // MainComponent::runAction

    // the card's buttons, also for the checks: "next", "back", "show", "do", "close", "chapters", "drill", "nextChapter"
    void click (const juce::String& button);
    const Machine& progress() const noexcept { return machine; }
    juce::Component* cardForCheck() const;
    juce::Component* windowForCheck() const;
    juce::Rectangle<int> ringForCheck() const;
    void tickForCheck() { tick(); }

    class Card;
    class Layer;
    class Window;
    class Drill;

private:
    void go (int chapter, int step); // the chapter's card, in the project open now
    void refresh();                  // the card shows the machine's step
    void place();
    void tick();
    void stepEntered();
    void save();
    EditContext context() const;

    Host host;
    bool persistent;
    Machine machine;
    std::set<std::string> ran; // actions since the step began
    std::unique_ptr<Card> card;
    std::unique_ptr<Layer> layer;
    juce::Component::SafePointer<juce::Component> windowContent;
};
// LYNX --courseshot <prefix> (ui/CourseShot.cpp): the whole course off screen, with pictures and checks
bool runCourseShot (const juce::String& prefix);
} // namespace lynx::course
