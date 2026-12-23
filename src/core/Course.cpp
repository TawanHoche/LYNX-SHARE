#include "core/Course.h"

#include <algorithm>
#include <sstream>

#include "core/CourseSong.h"

namespace lynx::course
{
std::vector<Chapter> firstSongChapters(); // CourseContent1.cpp
std::vector<Chapter> viewsChapters();     // CourseContent2.cpp
std::vector<Chapter> methodChapters();    // CourseContent3.cpp

namespace
{
const Text partTitles[partCount] { { "Your first song", "Votre premier morceau" },
                                   { "Every view, and further", "Toutes les vues, et plus loin" },
                                   { "A method, from idea to finished song", "Une méthode, de l'idée au morceau fini" } };
const Text partSummaries[partCount] { { "Set up LYNX and make First Light, 24 bars with the built-in instruments.",
                                        "Régler LYNX et créer Première lueur, 24 mesures avec les instruments intégrés." },
                                      { "The advanced functions of each window, the clip grid, recording, modulation and mixing.",
                                        "Les fonctions avancées de chaque fenêtre, la grille de clips, l'enregistrement, la modulation et le mixage." },
                                      { "Six stages on a song of your own, then a test without help.",
                                        "Six étapes sur un morceau à vous, puis un test sans aide." } };

constexpr const char* mark = "LYNX course"; // in the project's comments: this project is the course's own song

std::string key (const std::string& chapter, const std::string& step) { return chapter + "/" + step; }

bool stepExists (const std::string& id)
{
    const auto slash = id.find ('/');
    const auto c = slash == std::string::npos ? -1 : chapterIndex (id.substr (0, slash));
    if (c < 0)
        return false;
    const auto& steps = chapters()[(std::size_t) c].steps;
    return std::any_of (steps.begin(), steps.end(), [&] (const Step& s) { return id.compare (slash + 1, std::string::npos, s.id) == 0; });
}
} // namespace

const Text& partTitle (int part) { return partTitles[(std::size_t) std::clamp (part, 0, partCount - 1)]; }
const Text& partSummary (int part) { return partSummaries[(std::size_t) std::clamp (part, 0, partCount - 1)]; }

const std::vector<Chapter>& chapters()
{
    static const auto all = [] {
        auto list = firstSongChapters();
        for (auto* more : { &viewsChapters, &methodChapters })
            for (auto& c : (*more)())
                list.push_back (std::move (c));
        return list;
    }();
    return all;
}

int chapterIndex (const std::string& id)
{
    const auto& list = chapters();
    for (int i = 0; i < (int) list.size(); ++i)
        if (id == list[(std::size_t) i].id)
            return i;
    return -1;
}

int stepCount()
{
    int n = 0;
    for (const auto& c : chapters())
        n += (int) c.steps.size();
    return n;
}

int minutesTotal()
{
    int n = 0;
    for (const auto& c : chapters())
        n += c.minutes;
    return n;
}

Song startSong (bool french)
{
    auto s = Song::makeDefault();
    for (std::size_t i = 0; i < s.patterns.size(); ++i)
    {
        auto& p = s.patterns[i];
        p.notes.edit().clear();
        p.events.clear();
        p.name = "Pattern " + std::to_string (i + 1);
    }
    s.playlist.edit().clear();
    s.info.title = french ? "Première lueur" : "First Light";
    s.info.comments = mark;
    return s;
}

Song emptySong()
{
    auto s = startSong (false);
    s.info = {};
    return s;
}

bool isCourseSong (const Song& song) { return song.info.comments.rfind (mark, 0) == 0; }

Song songBefore (int chapter, const EditContext& context)
{
    auto s = startSong (context.french);
    const auto& list = chapters();
    for (int c = 0; c < std::min (chapter, (int) list.size()); ++c)
        if (list[(std::size_t) c].project == Project::course)
            for (const auto& step : list[(std::size_t) c].steps)
                if (step.edit != nullptr)
                    step.edit (s, context);
    return s;
}

std::vector<std::uint8_t> sampleWav()
{
    constexpr int rate = 44100;
    constexpr double pi = 3.14159265358979323846;
    const auto frames = (int) (rate * 4.0 * 60.0 / 118.0); // one bar
    std::vector<std::uint8_t> out;
    const auto text = [&out] (const char* t) { out.insert (out.end(), t, t + 4); };
    const auto number = [&out] (std::uint32_t v, int bytes) {
        for (int i = 0; i < bytes; ++i)
            out.push_back ((std::uint8_t) (v >> (8 * i)));
    };
    const auto data = (std::uint32_t) frames * 4;
    text ("RIFF");
    number (36 + data, 4);
    text ("WAVE");
    text ("fmt ");
    number (16, 4);
    number (1, 2); // PCM
    number (2, 2);
    number (rate, 4);
    number (rate * 4, 4);
    number (4, 2);
    number (16, 2);
    text ("data");
    number (data, 4);
    // A minor over three octaves: each note is two slightly detuned sines per side, struck and dying away
    const double notes[] { 110.0, 220.0, 261.6256, 329.6276, 440.0 };
    for (int i = 0; i < frames; ++i)
    {
        const auto t = (double) i / rate;
        const auto fade = std::min (1.0, (double) (frames - i) / (0.02 * rate)); // no click at the end
        for (int side = 0; side < 2; ++side)
        {
            double v = 0.0;
            for (int n = 0; n < 5; ++n)
                for (int h = 1; h <= 3; ++h)
                    v += std::sin (2.0 * pi * notes[n] * h * (1.0 + (side == 0 ? -0.0015 : 0.0015) * (n + 1)) * t) / (h * h) * std::exp (-t * (1.0 + 0.5 * h));
            v *= 0.12 * std::min (1.0, t / 0.005) * fade;
            number ((std::uint32_t) (std::uint16_t) (std::int16_t) std::lround (std::clamp (v, -1.0, 1.0) * 32767.0), 2);
        }
    }
    return out;
}

std::vector<std::string> drillActions (int chapter)
{
    std::vector<std::string> out;
    if (chapter < 0 || chapter >= (int) chapters().size())
        return out;
    for (const auto& step : chapters()[(std::size_t) chapter].steps)
    {
        std::istringstream in (step.keys);
        for (std::string id; std::getline (in, id, '|');)
            if (! id.empty() && std::find (out.begin(), out.end(), id) == out.end())
                out.push_back (id);
    }
    return out;
}

// --- state ----------------------------------------------------------------------------------------------------------------
std::string serialize (const State& state)
{
    std::ostringstream out;
    out << "lynx-course 1\n";
    if (! state.chapter.empty())
        out << "at " << state.chapter << ' ' << state.step << '\n';
    for (const auto& id : state.done)
        out << "done " << id << '\n';
    for (const auto& id : state.ended)
        out << "ended " << id << '\n';
    return out.str();
}

State parse (const std::string& text)
{
    State state;
    std::istringstream in (text);
    for (std::string line; std::getline (in, line);)
    {
        std::istringstream words (line);
        std::string what, id;
        words >> what >> id;
        if (what == "at")
        {
            int step = 0;
            words >> step;
            if (const auto c = chapterIndex (id); c >= 0)
            {
                state.chapter = id;
                state.step = std::clamp (step, 0, (int) chapters()[(std::size_t) c].steps.size());
            }
        }
        else if (what == "done" && stepExists (id))
            state.done.insert (id);
        else if (what == "ended" && chapterIndex (id) >= 0)
            state.ended.insert (id);
    }
    return state;
}

// --- machine --------------------------------------------------------------------------------------------------------------
void Machine::start (int chapter, const Song& song, int step)
{
    if (chapter < 0 || chapter >= (int) chapters().size())
        return;
    saved.chapter = chapters()[(std::size_t) chapter].id;
    running = true;
    now.clear();
    enter (step, song);
}

void Machine::enter (int step, const Song& song)
{
    const auto c = chapter();
    if (c < 0)
        return;
    const auto count = (int) chapters()[(std::size_t) c].steps.size();
    saved.step = std::clamp (step, 0, count);
    before = song;
    if (saved.step == count)
        saved.ended.insert (saved.chapter);
    // (observe() is what marks a step: a song that already has what the step asks for counts as done at once, except for the
    // checks that compare with `before`)
}

const Step* Machine::current() const
{
    const auto c = chapter();
    if (c < 0 || saved.step >= (int) chapters()[(std::size_t) c].steps.size())
        return nullptr;
    return &chapters()[(std::size_t) c].steps[(std::size_t) saved.step];
}

bool Machine::atEnd() const { return chapter() >= 0 && current() == nullptr; }

bool Machine::isDone (int chapter, int step) const
{
    if (chapter < 0 || chapter >= (int) chapters().size())
        return false;
    const auto& c = chapters()[(std::size_t) chapter];
    return step >= 0 && step < (int) c.steps.size() && saved.done.count (key (c.id, c.steps[(std::size_t) step].id)) > 0;
}

bool Machine::isDoneNow (int chapter, int step) const
{
    return isDone (chapter, step) && now.count (key (chapters()[(std::size_t) chapter].id, chapters()[(std::size_t) chapter].steps[(std::size_t) step].id)) > 0;
}

int Machine::doneIn (int chapter) const
{
    int n = 0;
    if (chapter >= 0 && chapter < (int) chapters().size())
        for (int i = 0; i < (int) chapters()[(std::size_t) chapter].steps.size(); ++i)
            n += isDone (chapter, i) ? 1 : 0;
    return n;
}

int Machine::doneCount() const { return (int) saved.done.size(); }

void Machine::mark (int chapter, int step)
{
    const auto& c = chapters()[(std::size_t) chapter];
    saved.done.insert (key (c.id, c.steps[(std::size_t) step].id));
    now.insert (key (c.id, c.steps[(std::size_t) step].id));
}

void Machine::next (const Song& song)
{
    if (const auto* step = current(); step != nullptr)
    {
        if (step->kind != Kind::song && ! step->exam)
            mark (chapter(), saved.step);
        enter (saved.step + 1, song);
    }
}

void Machine::back (const Song& song)
{
    if (saved.step > 0)
        enter (saved.step - 1, song);
}

bool Machine::observe (const Song& song)
{
    const auto* step = current();
    if (! running || step == nullptr || step->kind != Kind::song || step->check == nullptr || isDoneNow (chapter(), saved.step) || ! step->check (song, before))
        return false;
    mark (chapter(), saved.step);
    return true;
}

bool Machine::appShows (const std::string& stepId)
{
    const auto* step = current();
    if (! running || step == nullptr || step->kind != Kind::app || stepId != step->id || isDoneNow (chapter(), saved.step))
        return false;
    mark (chapter(), saved.step);
    return true;
}
} // namespace lynx::course
