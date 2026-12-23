#pragma once

// What the LYNX course reads in a song, and the song edits behind its "Do it for me" (core/Course.h). Every edit can run
// on any song: it makes the channel, pattern or insert it needs when it is not there.

#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "core/ClipLauncher.h"
#include "core/Course.h"
#include "core/Effects.h"
#include "core/FacetEq.h"
#include "core/FirstSongTour.h"
#include "core/MixSnapshots.h"
#include "core/NativeEngines.h"
#include "core/ProjectKey.h"
#include "core/Sections.h"
#include "core/SynthPresets.h"
#include "core/WavetableSynth.h"

namespace lynx::course::song
{
using IK = InstrumentKind;
using EK = EffectKind;
constexpr std::int64_t stepT = ticksPerStep, barT = 4 * ppq;

// --- reading ---------------------------------------------------------------------------------------------------------------
inline int find (const Song& s, IK kind)
{
    for (int i = 0; i < (int) s.channels.size(); ++i)
        if (s.channels[(std::size_t) i].instrument == kind)
            return i;
    return -1;
}

inline int notesOf (const Pattern& p, int channel)
{
    return (int) std::count_if (p.notes.begin(), p.notes.end(), [channel] (const Note& n) { return n.channel == channel; });
}

// The most notes one pattern has for a channel of that kind
inline int mostNotes (const Song& s, IK kind)
{
    int most = 0;
    for (const auto& p : s.patterns)
    {
        std::map<int, int> count;
        for (const auto& n : p.notes)
            if (n.channel >= 0 && n.channel < (int) s.channels.size() && s.channels[(std::size_t) n.channel].instrument == kind)
                most = std::max (most, ++count[n.channel]);
    }
    return most;
}

inline std::size_t noteCount (const Song& s)
{
    std::size_t n = 0;
    for (const auto& p : s.patterns)
        n += p.notes.size();
    return n;
}

inline bool hasSteps (const Song& s, IK kind, std::initializer_list<int> steps)
{
    for (const auto& p : s.patterns)
        for (int c = 0; c < (int) s.channels.size(); ++c)
            if (s.channels[(std::size_t) c].instrument == kind
                && std::all_of (steps.begin(), steps.end(), [&] (int step) {
                       return std::any_of (p.notes.begin(), p.notes.end(), [&] (const Note& n) { return n.channel == c && ! n.muted && n.start == step * stepT; });
                   }))
                return true;
    return false;
}

inline bool anyNote (const Song& s, bool (*match) (const Note&))
{
    return std::any_of (s.patterns.begin(), s.patterns.end(),
                        [match] (const Pattern& p) { return std::any_of (p.notes.begin(), p.notes.end(), match); });
}

inline bool velocitiesVary (const Song& s)
{
    for (const auto& p : s.patterns)
        for (int c = 0; c < (int) s.channels.size(); ++c)
        {
            float low = 2.0f, high = -1.0f;
            for (const auto& n : p.notes)
                if (n.channel == c)
                {
                    low = std::min (low, n.velocity);
                    high = std::max (high, n.velocity);
                }
            if (high - low > 0.05f)
                return true;
        }
    return false;
}

// How many different places hold a chord (three or more notes of one channel started within a sixteenth)
inline int chordCount (const Song& s, IK kind = IK::kick)
{
    int best = 0;
    for (const auto& p : s.patterns)
    {
        std::map<std::pair<int, std::int64_t>, int> at;
        for (const auto& n : p.notes)
            if (n.channel >= 0 && n.channel < (int) s.channels.size() && (kind == IK::kick || s.channels[(std::size_t) n.channel].instrument == kind))
                ++at[{ n.channel, n.start / stepT }];
        best = std::max (best, (int) std::count_if (at.begin(), at.end(), [] (const auto& e) { return e.second >= 3; }));
    }
    return best;
}

inline bool strummed (const Song& s)
{
    for (const auto& p : s.patterns)
        for (const auto& a : p.notes)
            for (const auto& b : p.notes)
                if (a.channel == b.channel && a.key != b.key && b.start > a.start && b.start - a.start < stepT / 2 && a.length > stepT && b.length > stepT)
                    return true;
    return false;
}

inline bool ownName (const std::string& name, const char* automatic) { return ! name.empty() && name.rfind (automatic, 0) != 0; }

inline int clips (const Song& s, ClipKind kind)
{
    return (int) std::count_if (s.playlist.begin(), s.playlist.end(), [kind] (const Clip& c) { return c.kind == kind; });
}
inline bool anyClip (const Song& s, bool (*match) (const Clip&)) { return std::any_of (s.playlist.begin(), s.playlist.end(), match); }

inline std::int64_t songEnd (const Song& s)
{
    std::int64_t end = 0;
    for (const auto& c : s.playlist)
        end = std::max (end, c.end());
    return end;
}

inline int patternsPlaced (const Song& s)
{
    std::set<int> used;
    for (const auto& c : s.playlist)
        if (c.kind == ClipKind::pattern)
            used.insert (c.pattern);
    return (int) used.size();
}

template <typename Match>
bool anyEffect (const Song& s, Match&& match, bool master = false)
{
    for (std::size_t t = master ? 0 : 1; t < s.mixer.size(); ++t)
        for (const auto& fx : s.mixer[t].effects)
            if (match (fx, (int) t))
                return true;
    return false;
}

inline bool isReverb (EK k)
{
    return k == EK::reverb || k == EK::reeverb1 || k == EK::reeverb2 || k == EK::luxeVerb || k == EK::convolver || k == EK::epochVerb || k == EK::atrium
           || k == EK::foilPlate || k == EK::nebula || k == EK::halo || k == EK::horizon || k == EK::pocketReverb || k == EK::pocketReverb2
           || k == EK::pocketReverbClassic;
}
inline bool isEcho (EK k)
{
    return k == EK::delay || k == EK::fruityDelay2 || k == EK::fruityDelay3 || k == EK::fruityDelayBank || k == EK::multibandDelay || k == EK::echoform
           || k == EK::spiralEcho || k == EK::latticeMod || k == EK::horizon || k == EK::flDelay1 || k == EK::pocketTapeDelay || k == EK::pocketTranceDelay;
}
inline bool isEq (EK k)
{
    return k == EK::eq || k == EK::parametricEq || k == EK::facetEq || k == EK::equo || k == EK::fl7BandEq || k == EK::pocketEq || k == EK::pocketGraphicEq;
}

// Another insert sends to insert `t`
inline bool receives (const Song& s, int t)
{
    return std::any_of (s.mixer.begin(), s.mixer.end(), [t] (const MixerTrack& m) {
        return std::any_of (m.sends.begin(), m.sends.end(), [t] (const MixerSend& send) { return send.target == t && send.level > 0.0f; });
    });
}

// Inserts that carry other inserts (their direct way to the Master is off)
inline int buses (const Song& s)
{
    std::set<int> found;
    for (const auto& m : s.mixer)
        if (! m.toMaster)
            for (const auto& send : m.sends)
                if (send.level > 0.0f)
                    found.insert (send.target);
    return (int) found.size();
}

// Every channel that makes sound has an insert of its own
inline bool channelsRouted (const Song& s)
{
    std::set<int> used;
    for (const auto& c : s.channels)
        if (c.instrument != IK::audioClip && (c.mixerTrack <= 0 || ! used.insert (c.mixerTrack).second))
            return false;
    return ! s.channels.empty();
}

// channels with notes, in any pattern
inline int channelsPlayed (const Song& s)
{
    std::set<int> played;
    for (const auto& p : s.patterns)
        for (const auto& n : p.notes)
            if (n.channel >= 0 && n.channel < (int) s.channels.size())
                played.insert (n.channel);
    return (int) played.size();
}

inline bool soundChanged (const Song& now, const Song& before)
{
    for (std::size_t i = 0; i < std::min (now.channels.size(), before.channels.size()); ++i)
    {
        const auto &a = now.channels[i], &b = before.channels[i];
        if (a.instrument == b.instrument
            && (! (a.synth == b.synth) || a.modelParams != b.modelParams || ! (a.pluginState == b.pluginState) || ! (a.sampler == b.sampler)))
            return true;
    }
    return false;
}

inline int gridClips (const Song& s)
{
    return s.clipGrid ? (int) std::count_if (s.clipGrid->clips.begin(), s.clipGrid->clips.end(), [] (const Clip& c) { return c.length > 0; }) : 0;
}

inline int parts (const Song& s) { return (int) std::max (s.sections().size(), (std::size_t) std::count_if (s.markers().begin(), s.markers().end(), [] (const Marker& m) { return ! m.isSignature() && ! m.name.empty(); })); }

// --- writing ----------------------------------------------------------------------------------------------------------------
inline Note note (int channel, std::int64_t start, std::int64_t length, int key, float velocity = 0.78f)
{
    Note n;
    n.channel = channel;
    n.start = start;
    n.length = length;
    n.key = key;
    n.velocity = velocity;
    return n;
}

inline int channel (Song& s, IK kind, const char* name, std::uint32_t colour, float volume = 0.7f)
{
    if (const auto at = find (s, kind); at >= 0)
        return at;
    natives::FlAccess none;
    none.fileExists = [] (const std::string&) { return false; };
    none.readFile = [] (const std::string&) { return std::vector<std::uint8_t> {}; };
    none.listPresets = [] (const std::string&) { return std::vector<std::string> {}; };
    auto made = natives::makeChannel (kind, none);
    auto c = made ? *made : ChannelDef {};
    c.instrument = kind;
    c.name = name;
    c.colour = colour;
    c.volume = volume;
    s.channels.push_back (std::move (c));
    return (int) s.channels.size() - 1;
}

// The pattern with that name; else an empty one gets it, else a new one
inline int pattern (Song& s, const char* name, std::uint32_t colour)
{
    int free = -1;
    for (int i = 0; i < (int) s.patterns.size(); ++i)
    {
        if (s.patterns[(std::size_t) i].name == name)
            return i;
        if (free < 0 && s.patterns[(std::size_t) i].notes.empty() && s.patterns[(std::size_t) i].events.empty())
            free = i;
    }
    if (free < 0)
    {
        s.patterns.emplace_back();
        free = (int) s.patterns.size() - 1;
    }
    s.patterns[(std::size_t) free].name = name;
    s.patterns[(std::size_t) free].colour = colour;
    return free;
}

// The pattern where a channel of that kind plays the most, else -1
inline int patternOf (const Song& s, IK kind)
{
    const auto c = find (s, kind);
    int best = -1, most = 0;
    for (int i = 0; c >= 0 && i < (int) s.patterns.size(); ++i)
        if (const auto n = notesOf (s.patterns[(std::size_t) i], c); n > most)
        {
            most = n;
            best = i;
        }
    return best;
}

inline void write (Song& s, int p, int c, const std::vector<Note>& notes)
{
    auto& list = s.patterns[(std::size_t) p].notes.edit();
    list.erase (std::remove_if (list.begin(), list.end(), [c] (const Note& n) { return n.channel == c; }), list.end());
    list.insert (list.end(), notes.begin(), notes.end());
    s.patterns[(std::size_t) p].sortNotes();
    s.currentPattern = p;
}

inline int beatPattern (Song& s, const EditContext&)
{
    if (const auto p = patternOf (s, IK::kick); p >= 0)
        return p;
    return s.patterns.empty() ? pattern (s, "Beat", 0xffe5383b) : std::clamp (s.currentPattern, 0, (int) s.patterns.size() - 1);
}

inline void drum (Song& s, const EditContext& x, IK kind, const char* name, std::initializer_list<int> steps)
{
    const auto c = channel (s, kind, name, 0, 0.8f);
    const auto p = beatPattern (s, x);
    std::vector<Note> notes;
    for (const auto step : steps)
        notes.push_back (note (c, step * stepT, stepT, 60));
    write (s, p, c, notes);
}

constexpr int roots[4] { 33, 29, 36, 31 }; // A F C G
constexpr int chordKeys[4][3] { { 57, 60, 64 }, { 53, 57, 60 }, { 55, 60, 64 }, { 55, 59, 62 } };

inline int bass (Song& s) { return channel (s, IK::tetra, "Bass", 0xff3f88c5); }
inline int chords (Song& s, const EditContext& x) { return channel (s, IK::helix, x.french ? "Accords" : "Chords", 0xff8e6fd8, 0.55f); }
inline int bells (Song& s, const EditContext& x) { return channel (s, IK::lynxModel, x.french ? "Cloches" : "Bells", 0xffe0a030, 0.55f); }
inline int lead (Song& s) { return channel (s, IK::synth, "Synth", 0xff44a06a); }

inline void writeBass (Song& s, int bars)
{
    const auto c = bass (s);
    const auto p = pattern (s, "Bass", 0xff3f88c5);
    std::vector<Note> notes;
    for (int b = 0; b < bars; ++b)
        for (const auto step : { 0, 3, 6, 10, 14 })
            notes.push_back (note (c, b * barT + step * stepT, 2 * stepT, roots[b % 4], step == 0 ? 0.86f : 0.74f));
    write (s, p, c, notes);
}

inline void writeChords (Song& s, const EditContext& x, std::int64_t strum = 0)
{
    const auto c = chords (s, x);
    const auto p = pattern (s, x.french ? "Accords" : "Chords", 0xff8e6fd8);
    std::vector<Note> notes;
    for (int b = 0; b < 4; ++b)
        for (int k = 0; k < 3; ++k)
            notes.push_back (note (c, b * barT + k * strum, barT - k * strum, chordKeys[b][k], 0.66f));
    write (s, p, c, notes);
}

inline void writeMelody (Song& s, const EditContext& x)
{
    static const std::pair<int, int> tune[] { { 0, 76 }, { 3, 72 }, { 6, 74 }, { 8, 76 }, { 12, 79 }, { 16, 77 }, { 19, 76 }, { 22, 72 }, { 24, 69 }, { 32, 76 },
                                              { 35, 79 }, { 38, 76 }, { 40, 72 }, { 44, 74 }, { 48, 74 }, { 51, 71 }, { 54, 74 }, { 56, 79 }, { 60, 71 } };
    const auto c = lead (s);
    const auto p = pattern (s, x.french ? "Mélodie" : "Melody", 0xff44a06a);
    std::vector<Note> notes;
    for (const auto& [step, key] : tune)
        notes.push_back (note (c, step * stepT, 2 * stepT, key, step % 16 == 0 ? 0.84f : 0.7f));
    write (s, p, c, notes);
}

inline void writeBells (Song& s, const EditContext& x)
{
    const auto c = bells (s, x);
    const auto p = pattern (s, x.french ? "Cloches" : "Bells", 0xffe0a030);
    std::vector<Note> notes;
    for (int b = 0; b < 4; ++b)
        for (int k = 0; k < 3; ++k)
            notes.push_back (note (c, b * barT + (2 + k * 5) * stepT, 3 * stepT, chordKeys[b][2 - k] + 12, 0.6f));
    write (s, p, c, notes);
}

inline Clip patternClip (int pattern, int track, std::int64_t bar, std::int64_t bars)
{
    Clip c;
    c.pattern = pattern;
    c.track = track;
    c.start = bar * barT;
    c.length = bars * barT;
    return c;
}

// Clips of `pattern` end to end over [from, to) bars, one per `each` bars
inline void paint (Song& s, int pattern, int track, int from, int to, int each)
{
    if (pattern < 0)
        return;
    for (int b = from; b < to; b += each)
        s.playlist.push_back (patternClip (pattern, track, b, std::min (each, to - b)));
}

inline void nameTrack (Song& s, int track, const std::string& name)
{
    if ((int) s.playlistTracks.size() <= track)
        s.playlistTracks.resize ((std::size_t) track + 1);
    s.playlistTracks[(std::size_t) track].name = name;
}

inline int freeTrack (const Song& s)
{
    int last = -1;
    for (const auto& c : s.playlist)
        last = std::max (last, c.track);
    return last + 1;
}

// The patterns of the song that hold notes, in order
inline std::vector<int> filledPatterns (const Song& s)
{
    std::vector<int> out;
    for (int i = 0; i < (int) s.patterns.size(); ++i)
        if (! s.patterns[(std::size_t) i].notes.empty())
            out.push_back (i);
    return out;
}

// The 24 bars of "First Light" from the patterns there are: intro 4, verse 8, chorus 8, outro 4
inline void arrange (Song& s)
{
    auto& list = s.playlist.edit();
    list.erase (std::remove_if (list.begin(), list.end(), [] (const Clip& c) { return c.kind == ClipKind::pattern; }), list.end());
    const auto beat = patternOf (s, IK::kick);
    paint (s, beat, 0, 4, 20, 1);
    paint (s, patternOf (s, IK::tetra), 1, 4, 20, 4);
    paint (s, patternOf (s, IK::helix), 2, 0, 24, 4);
    paint (s, patternOf (s, IK::synth), 3, 12, 20, 4);
    paint (s, patternOf (s, IK::lynxModel), 4, 0, 4, 4);
    paint (s, patternOf (s, IK::lynxModel), 4, 12, 24, 4);
    for (const auto& [track, kind] : { std::pair { 0, IK::kick }, { 1, IK::tetra }, { 2, IK::helix }, { 3, IK::synth }, { 4, IK::lynxModel } })
        if (const auto p = patternOf (s, kind); p >= 0)
            nameTrack (s, track, kind == IK::kick ? "Beat" : s.patterns[(std::size_t) p].name);
}

// the channel's own insert (0: there is no such channel)
inline int insertFor (Song& s, int ch)
{
    if (ch < 0 || ch >= (int) s.channels.size())
        return 0;
    if (s.mixer.empty())
        s.mixer = Song::defaultMixer();
    auto& c = s.channels[(std::size_t) ch];
    if (c.mixerTrack > 0)
        return c.mixerTrack;
    for (int t = 1; t < (int) s.mixer.size(); ++t)
        if (! s.insertInUse (t))
        {
            c.mixerTrack = t;
            s.mixer[(std::size_t) t].name = c.name;
            s.mixer[(std::size_t) t].colour = c.colour;
            return t;
        }
    return 0;
}

inline int freeInsert (Song& s, const std::string& name, std::uint32_t colour = 0)
{
    if (s.mixer.empty())
        s.mixer = Song::defaultMixer();
    for (int t = 1; t < (int) s.mixer.size(); ++t)
        if (! s.insertInUse (t))
        {
            s.mixer[(std::size_t) t].name = name;
            s.mixer[(std::size_t) t].colour = colour;
            return t;
        }
    return 0;
}

inline void send (Song& s, int from, int to, float level)
{
    if (from <= 0 || to <= 0 || from == to)
        return;
    auto& sends = s.mixer[(std::size_t) from].sends;
    if (std::none_of (sends.begin(), sends.end(), [to] (const MixerSend& m) { return m.target == to; }))
        sends.push_back ({ to, level, false });
}

// Three inserts that carry the others: drums, music, voices and effects
inline void makeBuses (Song& s, const EditContext& x)
{
    const auto drums = freeInsert (s, x.french ? "BUS Batterie" : "BUS Drums", 0xffe5383b);
    const auto music = freeInsert (s, x.french ? "BUS Musique" : "BUS Music", 0xff8e6fd8);
    if (drums <= 0 || music <= 0)
        return;
    for (int i = 0; i < (int) s.channels.size(); ++i)
    {
        const auto kind = s.channels[(std::size_t) i].instrument;
        if (kind == IK::audioClip)
            continue;
        const auto t = insertFor (s, i);
        if (t <= 0 || ! s.mixer[(std::size_t) t].toMaster)
            continue;
        const auto isDrum = kind == IK::kick || kind == IK::snare || kind == IK::hat || kind == IK::clap || kind == IK::fpc;
        send (s, t, isDrum ? drums : music, 1.0f);
        s.mixer[(std::size_t) t].toMaster = false;
    }
}

inline int automate (Song& s, const AutomationTarget& target, const std::string& name, std::vector<AutomationPoint> points, std::int64_t start)
{
    Automation a;
    a.name = name;
    a.target = target;
    const auto length = points.back().tick;
    a.points = std::move (points);
    s.automations.push_back (std::move (a));
    Clip c;
    c.kind = ClipKind::automation;
    c.automation = (int) s.automations.size() - 1;
    c.track = freeTrack (s);
    c.start = start;
    c.length = length;
    s.playlist.push_back (c);
    return c.automation;
}

inline int firstAudioClip (const Song& s)
{
    for (int i = 0; i < (int) s.playlist.size(); ++i)
        if (s.playlist[(std::size_t) i].kind == ClipKind::audio)
            return i;
    return -1;
}

inline int addSample (Song& s, const EditContext& x, int bar)
{
    ChannelDef c;
    c.instrument = IK::audioClip;
    c.name = x.french ? "Montée" : "Riser";
    c.colour = 0xff5a87b8;
    c.samplePath = x.sampleFile;
    c.volume = 0.6f;
    s.channels.push_back (std::move (c));
    Clip clip;
    clip.kind = ClipKind::audio;
    clip.channel = (int) s.channels.size() - 1;
    clip.track = freeTrack (s);
    clip.start = bar * barT;
    clip.length = barT;
    s.playlist.push_back (clip);
    return (int) s.playlist.size() - 1;
}

inline void sectionsOver (Song& s, const EditContext& x)
{
    static const int lengths[] { 4, 8, 8, 4 };
    static const char* en[] { "Intro", "Verse", "Chorus", "Outro" };
    static const char* fr[] { "Intro", "Couplet", "Refrain", "Outro" };
    s.sections().clear();
    std::int64_t at = 0;
    for (int i = 0; i < 4; ++i)
    {
        sections::addRange (s, at, at + lengths[i] * barT, x.french ? fr[i] : en[i]);
        at += lengths[i] * barT;
    }
}
} // namespace lynx::course::song
