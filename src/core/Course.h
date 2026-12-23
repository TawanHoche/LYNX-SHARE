#pragma once

// The LYNX course (Help > LYNX course...): a guided course in three parts, in English and French. Part 1 sets the app up
// and builds a whole song with the built-in instruments, part 2 visits every view and the advanced functions, part 3 is a
// way of working from the first idea to the archived song. No JUCE here: the chapters, what each step checks in the song,
// the song edits behind "Do it for me", and the state kept across restarts. The window and the step card are in
// ui/Course.h, the main window's side in ui/MainCourse.cpp.
//
// The texts are held here in both languages, not in resources/i18n: the course exists in English and French only, and any
// other interface language shows the English one. In a text, [[Export audio]] is a command as the interface names it (it
// is translated with the interface's own table, so it always matches the menu) and {{edit.undo}} the user's own key of
// that key-map action.

#include <cstdint>
#include <functional>
#include <set>
#include <string>
#include <vector>

#include "core/Song.h"

namespace lynx::course
{
struct Text
{
    const char* en = "";
    const char* fr = "";
    const char* in (bool french) const noexcept { return french ? fr : en; }
};

// How a step is known to be done
enum class Kind
{
    song, // the song shows it, however it was done
    app,  // the app shows it: a window, a layout, a key-map action that ran (Step::app)
    you   // only the user can tell: Next
};

// What "Do it for me" needs besides the song
struct EditContext
{
    std::string sampleFile; // a WAV written from sampleWav()
    bool french = false;    // the names it gives
};

struct Step
{
    const char* id = "";
    Kind kind = Kind::you;
    Text title, text;
    const char* keys = "";   // the key-map actions it teaches, separated by '|' (the chapter's shortcut drill)
    const char* open = "";   // the opener of the Tools guide ("panel:", "action:", "window:") or "layout:<id>"
    const char* target = ""; // the control to ring (toolsguide::parseTarget)
    const char* app = "";    // Kind::app: "shown:<locator>", "action:<id>", "layout:<id>", "playing"; any of them, '|'
    bool (*check) (const Song& now, const Song& before) = nullptr; // Kind::song; `before` = the song when the step began
    void (*edit) (Song& song, const EditContext& context) = nullptr;
    bool exam = false; // the final test: no ring and no help
};

// Which project a chapter works in
enum class Project
{
    course, // the course's own song, as the chapters before it leave it
    own,    // whatever project is open
    fresh   // a new, empty course project
};

struct Chapter
{
    const char* id = "";
    int part = 0; // 0..partCount-1
    int minutes = 0;
    Text title, summary;
    Project project = Project::course;
    std::vector<Step> steps;
};

constexpr int partCount = 3;
const Text& partTitle (int part);
const Text& partSummary (int part);

const std::vector<Chapter>& chapters();
int chapterIndex (const std::string& id); // -1: none
int stepCount();
int minutesTotal();

// The course's project: LYNX's default channels with an empty first pattern
Song startSong (bool french);
Song emptySong(); // the same without being the course's song (Project::fresh)
bool isCourseSong (const Song& song);
// The course's song as the chapters before `chapter` leave it (every edit they have, in order)
Song songBefore (int chapter, const EditContext& context);

// A one-bar chord swell at 118 BPM (16-bit stereo WAV), made by calculation: the course needs an audio file and LYNX
// ships none
std::vector<std::uint8_t> sampleWav();

// The key-map actions a chapter teaches, each once: its shortcut drill
std::vector<std::string> drillActions (int chapter);

// --- the state kept across restarts -------------------------------------------------------------------------------------
struct State
{
    std::string chapter;         // the chapter in progress ("" = none)
    int step = 0;                // its step
    std::set<std::string> done;  // "<chapter>/<step>" checked, or confirmed by the user
    std::set<std::string> ended; // chapters gone through to the end
    bool operator== (const State&) const = default;
};
std::string serialize (const State& state);
State parse (const std::string& text); // unknown lines, chapters and steps are left out

// --- moving through a chapter ---------------------------------------------------------------------------------------------
class Machine
{
public:
    explicit Machine (State initial = {}) : saved (std::move (initial)) {}
    const State& state() const noexcept { return saved; }

    void start (int chapter, const Song& song, int step = 0);
    void pause() noexcept { running = false; }
    bool isRunning() const noexcept { return running; }
    bool canContinue() const { return chapterIndex (saved.chapter) >= 0; }

    int chapter() const { return chapterIndex (saved.chapter); }
    int step() const noexcept { return saved.step; }
    const Step* current() const; // null: not in a step (the chapter's end)
    bool atEnd() const;          // the chapter's last page
    bool isDone (int chapter, int step) const;    // ever (what the chapter list counts)
    bool isDoneNow (int chapter, int step) const; // since start(): a chapter done again starts undone, as its song does
    int doneIn (int chapter) const;
    int doneCount() const;

    void next (const Song& song);  // a step the song can't show counts as done: the user says so (not in the final test)
    void back (const Song& song);
    // The song changed, or the app reports what a Kind::app step waits for; true when the current step just became done
    bool observe (const Song& song);
    bool appShows (const std::string& stepId);
    const Song& songAtStep() const noexcept { return before; }

private:
    void enter (int step, const Song& song);
    void mark (int chapter, int step);
    State saved;
    std::set<std::string> now; // the steps done since start()
    Song before;
    bool running = false;
};
} // namespace lynx::course
