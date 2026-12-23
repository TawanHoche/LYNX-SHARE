// --- The LYNX course (core/Course.h): the chapters' texts name real commands and keys, every "Do it for me" does what its
// step checks, the finished song sounds, the final test can be passed, and the state and the way through a chapter.
// LYNX_COURSE_REPORT=1 prints the song's measurements.

#include "core/Course.h"
#include "core/CourseSong.h"
#include "core/ToolsGuide.h"

namespace coursetest
{
using namespace lynx;

inline std::vector<std::string> between (const std::string& text, const std::string& open, const std::string& close)
{
    std::vector<std::string> out;
    for (std::size_t at = 0; (at = text.find (open, at)) != std::string::npos;)
    {
        const auto end = text.find (close, at);
        CHECK (end != std::string::npos);
        if (end == std::string::npos)
            break;
        out.push_back (text.substr (at + open.size(), end - at - open.size()));
        at = end;
    }
    return out;
}

inline std::vector<std::string> split (const std::string& text)
{
    std::vector<std::string> out;
    std::istringstream in (text);
    for (std::string part; std::getline (in, part, '|');)
        out.push_back (part);
    return out;
}

// a step's edit on the song as the chapter has it when the step begins
inline const course::EditContext context { "/nowhere/course-chord.wav", false };
} // namespace coursetest

TEST (course_texts_name_real_commands_and_keys)
{
    using namespace lynx;
    using namespace coursetest;
    std::map<std::string, std::string> french;
    {
        std::istringstream in (i18ntest::readFile ("resources/i18n/fr.txt"));
        for (std::string line; std::getline (in, line);)
            if (const auto eq = line.find ("\" = \""); eq != std::string::npos && line.front() == '"')
                french[line.substr (1, eq - 1)] = line.substr (eq + 5);
    }
    CHECK (french.size() > 1000);
    std::set<std::string> ids;
    int lastPart = 0;
    for (const auto& c : course::chapters())
    {
        CHECK (ids.insert (c.id).second);
        CHECK (c.part >= lastPart && c.part < course::partCount);
        lastPart = c.part;
        CHECK (c.minutes > 0 && ! c.steps.empty());
        std::set<std::string> steps;
        for (const auto& s : c.steps)
        {
            const auto where = std::string (c.id) + "/" + s.id;
            CHECK (steps.insert (s.id).second);
            const auto bad = [&where] (const std::string& what) { std::printf ("  %s: %s\n", where.c_str(), what.c_str()); return false; };
            CHECK (*s.title.en && *s.title.fr && *s.text.en && *s.text.fr);
            CHECK (std::string (s.title.en) != s.title.fr);
            const std::string en = s.text.en, fr = s.text.fr;
            // the same commands and keys in both languages, and each exists
            auto a = between (en, "[[", "]]"), b = between (fr, "[[", "]]");
            for (const auto& name : a)
                CHECK (french.count (name) == 1 || bad ("no such command: " + name));
            std::sort (a.begin(), a.end());
            std::sort (b.begin(), b.end());
            CHECK (a == b || bad ("the two languages name other commands"));
            a = between (en, "{{", "}}");
            b = between (fr, "{{", "}}");
            for (const auto& id : a)
                CHECK (keys::findAction (id) != nullptr || bad ("no such action: " + id));
            std::sort (a.begin(), a.end());
            std::sort (b.begin(), b.end());
            CHECK (a == b || bad ("the two languages name other keys"));
            for (const auto& id : split (s.keys))
                CHECK (keys::findAction (id) != nullptr || bad ("no such key: " + id));
            // the control to ring and what to open
            CHECK (*s.target == 0 || ! toolsguide::parseTarget (s.target).empty());
            for (const auto& l : toolsguide::parseTarget (s.target))
                CHECK (l.kind != "tip" || french.count (l.value) == 1 || bad ("no such control: " + l.value));
            const std::string open = s.open;
            CHECK (open.empty() || open.rfind ("panel:", 0) == 0 || open.rfind ("action:", 0) == 0 || open.rfind ("window:", 0) == 0 || open.rfind ("layout:", 0) == 0);
            if (open.rfind ("action:", 0) == 0)
                CHECK (keys::findAction (open.substr (7)) != nullptr || bad ("opens nothing: " + open));
            // each kind has its way to be done
            CHECK ((s.kind == course::Kind::song) == (s.check != nullptr));
            CHECK ((s.kind == course::Kind::app) == (*s.app != 0));
            CHECK (s.edit == nullptr || s.kind == course::Kind::song);
            CHECK (! s.exam || (s.edit == nullptr && *s.open == 0 && *s.target == 0));
            for (const auto& what : split (s.app))
            {
                CHECK (what == "playing" || what.rfind ("shown:", 0) == 0 || what.rfind ("action:", 0) == 0 || what.rfind ("layout:", 0) == 0);
                if (what.rfind ("action:", 0) == 0)
                    CHECK (keys::findAction (what.substr (7)) != nullptr || bad ("waits for nothing: " + what));
            }
        }
    }
    CHECK (course::chapters().size() == 26);
    CHECK (course::chapterIndex ("nope") == -1);
    // the first two parts teach at least forty different keys
    std::set<std::string> taught;
    for (int c = 0; c < (int) course::chapters().size(); ++c)
        for (const auto& id : course::drillActions (c))
            taught.insert (id);
    CHECK (taught.size() >= 40);
    if (std::getenv ("LYNX_COURSE_REPORT") != nullptr)
        std::printf ("  %d chapters, %d steps, %d minutes, %d keys\n", (int) course::chapters().size(), course::stepCount(), course::minutesTotal(), (int) taught.size());
}

TEST (course_do_it_for_me_does_what_the_step_checks)
{
    using namespace lynx;
    using namespace coursetest;
    for (const auto french : { false, true })
    {
        auto x = context;
        x.french = french;
        auto s = course::startSong (french);
        CHECK (course::isCourseSong (s));
        CHECK (! s.patterns.empty() && s.patterns[0].name == "Pattern 1"); // (a pattern without a name shows as an empty box)
        CHECK (! course::isCourseSong (course::emptySong()));
        CHECK (! course::isCourseSong (Song::makeDefault()));
        for (const auto& c : course::chapters())
        {
            if (c.project == course::Project::fresh)
                s = course::emptySong();
            for (const auto& step : c.steps)
                if (step.edit != nullptr)
                {
                    const auto before = s;
                    const auto already = step.check (s, before);
                    step.edit (s, x);
                    const auto ok = step.check (s, before);
                    CHECK (ok);
                    // only a step the song may meet by itself is done before anything is changed
                    const auto id = std::string (c.id) + "/" + step.id;
                    if (! ok || (already && id != "mixday/balance" && id != "structure/sections" && id != "mix2/bus"))
                        std::printf ("  %s: %s\n", id.c_str(), ok ? "was done already" : "not done by its edit");
                    CHECK (! already || id == "mixday/balance" || id == "structure/sections");
                    for (const auto& p : s.patterns)
                        for (std::size_t n = 1; n < p.notes.size(); ++n)
                            CHECK (p.notes[n - 1].start <= p.notes[n].start);
                    for (const auto& ch : s.channels)
                        CHECK (ch.mixerTrack >= 0 && ch.mixerTrack < (int) s.mixer.size());
                }
        }
        // every edit also works on a song that has nothing of the course (a user's own)
        for (const auto& c : course::chapters())
            for (const auto& step : c.steps)
                if (step.edit != nullptr)
                {
                    auto own = Song::makeDefault();
                    step.edit (own, x);
                    auto bare = Song();
                    bare.channels.clear();
                    bare.patterns.clear();
                    bare.mixer.clear();
                    step.edit (bare, x);
                }
    }
}

TEST (course_song_grows_chapter_by_chapter_and_sounds)
{
    using namespace lynx;
    using namespace coursetest;
    const auto count = (int) course::chapters().size();
    CHECK (course::songBefore (0, context).patterns == course::startSong (false).patterns);
    for (int c = 0; c < count; ++c)
        for (const auto& step : course::chapters()[(std::size_t) c].steps)
            if (step.edit != nullptr && course::chapters()[(std::size_t) c].project == course::Project::course && c < 3)
                CHECK (! step.check (course::songBefore (c, context), course::songBefore (c, context)));
    // First Light, as part 1 leaves it: 24 bars, five instruments, not silent, not clipping
    auto song = course::songBefore (course::chapterIndex ("rack2"), context);
    CHECK (std::abs (song.bpm - 118.0) < 0.01);
    CHECK (course::song::songEnd (song) == 24 * course::song::barT);
    song.mode = PlayMode::song;
    const auto m = tour190dv::render (song);
    CHECK (m.finite);
    CHECK (m.lufs > -26.0 && m.lufs < -7.0);
    CHECK (m.truePeak < 0.0); // (it does not clip, also once converted)
    CHECK (std::abs (m.seconds - 24 * 4 * 60.0 / 118.0) < 1.0);
    if (std::getenv ("LYNX_COURSE_REPORT") != nullptr)
        std::printf ("  First Light: %.1f LUFS, true peak %.1f dB, %.1f s\n", m.lufs, m.truePeak, m.seconds);
}

TEST (course_sample_is_a_sound_wav)
{
    using namespace lynx;
    const auto wav = course::sampleWav();
    CHECK (wav.size() > 300000);
    CHECK (std::memcmp (wav.data(), "RIFF", 4) == 0 && std::memcmp (wav.data() + 8, "WAVE", 4) == 0);
    const auto at = [&wav] (std::size_t i) { return (std::int16_t) (std::uint16_t) (wav[i] | (wav[i + 1] << 8)); };
    int peak = 0;
    for (std::size_t i = 44; i + 1 < wav.size(); i += 2)
        peak = std::max (peak, std::abs ((int) at (i)));
    CHECK (peak > 6000 && peak < 32767);
    CHECK (std::abs ((int) at (wav.size() - 2)) < 200); // (no click at the end)
}

TEST (course_final_test_can_be_passed_and_starts_undone)
{
    using namespace lynx;
    using namespace coursetest;
    const auto& test = course::chapters().back();
    const auto empty = course::emptySong();
    for (const auto& step : test.steps)
        if (step.check != nullptr)
            CHECK (! step.check (empty, empty));
    auto s = course::songBefore (course::chapterIndex ("rack2"), context);
    s.bpm = 96.0;
    for (const auto& step : test.steps)
        if (step.check != nullptr)
        {
            const auto ok = step.check (s, empty);
            CHECK (ok);
            if (! ok)
                std::printf ("  test/%s: the course's song does not pass it\n", step.id);
        }
}

TEST (course_state_and_way_through_a_chapter)
{
    using namespace lynx;
    using namespace coursetest;
    course::State state;
    state.chapter = "beat";
    state.step = 2;
    state.done = { "beat/kick", "setup/audio" };
    state.ended = { "setup" };
    CHECK (course::parse (course::serialize (state)) == state);
    CHECK (course::parse ("") == course::State {});
    const auto odd = course::parse ("lynx-course 9\nat beat 900\ndone beat/nothing\ndone gone\nended nope\nnew thing\n");
    CHECK (odd.chapter == "beat" && odd.done.empty() && odd.ended.empty());
    CHECK (odd.step == (int) course::chapters()[(std::size_t) course::chapterIndex ("beat")].steps.size());

    course::Machine m;
    CHECK (! m.canContinue() && m.current() == nullptr);
    auto s = course::startSong (false);
    const auto beat = course::chapterIndex ("beat");
    m.start (beat, s);
    CHECK (m.isRunning() && m.step() == 0 && ! m.observe (s));
    m.current()->edit (s, context);
    CHECK (m.observe (s));
    CHECK (m.isDone (beat, 0) && m.step() == 0); // (it waits for Next)
    CHECK (! m.observe (s));                     // (told once)
    m.next (s);
    m.next (s); // the clap skipped: not done
    CHECK (m.step() == 2 && m.doneIn (beat) == 1);
    m.back (s);
    CHECK (m.step() == 1);
    m.pause();
    m.current()->edit (s, context);
    CHECK (! m.observe (s)); // (closed: nothing is checked)
    for (int i = 0; i < 20; ++i)
        m.next (s);
    CHECK (m.atEnd() && m.state().ended.count ("beat") == 1);

    // the chapter again, on an empty song: its steps are to do again, and stay counted in the chapter list
    auto again = course::startSong (false);
    m.start (beat, again);
    CHECK (m.isDone (beat, 0) && ! m.isDoneNow (beat, 0) && ! m.observe (again));
    m.current()->edit (again, context);
    CHECK (m.observe (again) && m.isDoneNow (beat, 0));

    // a step only the user can tell counts when they go on; in the final test an app step has to be seen
    m.start (course::chapterIndex ("setup"), s, 1);
    m.next (s);
    CHECK (m.isDone (course::chapterIndex ("setup"), 1));
    const auto last = course::chapterIndex ("test"), listen = 10;
    m.start (last, s, listen);
    CHECK (std::string (m.current()->id) == "listen");
    m.next (s);
    CHECK (! m.isDone (last, listen));
    m.back (s);
    CHECK (! m.appShows ("save"));
    CHECK (m.appShows ("listen") && m.isDone (last, listen));
}
