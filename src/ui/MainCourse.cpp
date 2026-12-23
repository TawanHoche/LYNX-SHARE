// The main window's side of the LYNX course (core/Course.h, ui/Course.h): what its steps open and look at.

#include "ui/Course.h"
#include "ui/MainComponent.h"
#include "ui/ShortcutManager.h"
#include "ui/ToolsGuide.h"

#include <algorithm>

namespace lynx
{
course::Guide& MainComponent::getCourse()
{
    if (courseGuide != nullptr)
        return *courseGuide;
    course::Host host;
    host.window = [this]() -> juce::Component* { return this; };
    host.song = [this]() -> const Song& { return engine.getSong(); };
    host.edit = [this] (const std::function<void (Song&)>& edit) { engine.editSong (edit); };
    host.selectChannel = [this] (int channel) { engine.setSelectedChannel (channel); };
    host.replace = [safe = juce::Component::SafePointer<MainComponent> (this)] (std::function<Song()> make, std::function<void()> then) {
        if (safe != nullptr)
            safe->confirmDiscard ([safe, make = std::move (make), then = std::move (then)] {
                if (safe == nullptr)
                    return;
                safe->startNewProject (make(), {});
                then();
            });
    };
    host.open = [this] (const std::string& what) {
        const auto style = what == "layout:pattern"      ? layoutstyle::Style::pattern
                           : what == "layout:clipLaunch" ? layoutstyle::Style::clipLaunch
                                                         : layoutstyle::Style::simple;
        if (what.rfind ("layout:", 0) != 0)
            openGuideTarget (what);
        else if (style != layoutStyle)
        {
            setLayoutStyle (style);
            saveUiSettings();
        }
    };
    host.locate = [this] (const std::string& target) {
        toolsguide::Row row;
        row.target = target;
        return target.empty() ? nullptr : getToolsGuide().locate (row);
    };
    host.layout = [this]() -> std::string {
        return layoutStyle == layoutstyle::Style::simple ? "simple" : layoutStyle == layoutstyle::Style::clipLaunch ? "clipLaunch" : "pattern";
    };
    host.playing = [this] { return engine.getTransport().playing.load(); };
    host.keys = [this] (const std::string& action) { return shortcutText (action.c_str()).trim(); };
    host.isKeyOf = [this] (const std::string& action, const juce::KeyPress& key) {
        const auto& chords = keyMap.chordsFor (action);
        return std::find (chords.begin(), chords.end(), chordFromKeyPress (key)) != chords.end();
    };
    courseGuide = std::make_unique<course::Guide> (std::move (host), persistent);
    return *courseGuide;
}

void MainComponent::showCourse() { getCourse().showWindow(); }
} // namespace lynx
