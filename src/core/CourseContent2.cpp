// The LYNX course, part 2: every view and the advanced functions (core/Course.h).

#include "core/Comping.h"
#include "core/CourseSong.h"
#include "core/TrackVersions.h"

namespace lynx::course
{
using namespace song;

std::vector<Chapter> viewsChapters()
{
    using S = const Song&;
    using X = const EditContext&;
    std::vector<Chapter> out;

    out.push_back ({ "rack2", 1, 16, { "Channel rack, further", "Channel Rack, plus loin" },
                     { "Euclidean fills, loop points, cut groups and swing per channel", "Remplissages euclidiens, points de boucle, cut groups et swing par canal" }, Project::course, {
        { "euclid", Kind::song, { "Let a fill write a rhythm", "Laisser un remplissage écrire un rythme" },
          { "Clone the beat pattern. Right-click the Snare and choose [[Euclidean fill...]]: 5 hits over 16 steps, spread as evenly as they can be. Many traditional rhythms are made this way. [[Advanced fill...]], just next to it, goes further.",
            "Clonez le pattern du beat. Clic droit sur Snare, puis [[Euclidean fill...]] : 5 coups sur 16 cases, répartis le plus également possible. Beaucoup de rythmes traditionnels sont faits ainsi. [[Advanced fill...]], juste à côté, va plus loin." },
          "pattern.clone", "panel:channelRack", "panel:channelRack", "", [] (S s, S before) { return noteCount (s) > noteCount (before) && mostNotes (s, IK::snare) >= 5; },
          [] (Song& s, X x) {
              const auto p = pattern (s, x.french ? "Percussions" : "Percussion", 0xffc77d3b);
              s.currentPattern = p;
              const auto c = channel (s, IK::snare, "Snare", 0, 0.8f);
              std::vector<Note> notes;
              for (const auto step : { 0, 3, 6, 10, 13 })
                  notes.push_back (note (c, step * stepT, stepT, 60, 0.55f));
              write (s, p, c, notes);
          } },
        { "loop", Kind::song, { "Give one channel its own length", "Donner sa propre longueur à un canal" },
          { "Drag the [[Loop point]] of a channel to 6 or 12 steps while the others keep 16. The parts shift against each other and the loop takes much longer to repeat itself: that is polymeter. [[Burn to pattern]] writes the result as notes.",
            "Faites glisser le [[Loop point]] d'un canal sur 6 ou 12 cases pendant que les autres en gardent 16. Les parties se décalent entre elles et la boucle met bien plus longtemps à se répéter : c'est la polymétrie. [[Burn to pattern]] écrit le résultat en notes." },
          "", "panel:channelRack", "panel:channelRack", "", [] (S s, S) {
              return std::any_of (s.patterns.begin(), s.patterns.end(), [] (const Pattern& p) {
                  return std::any_of (p.channelLoops.begin(), p.channelLoops.end(), [] (const ChannelLoop& l) { return l.setting != ChannelLoop::dontLoop; });
              });
          },
          [] (Song& s, X x) {
              const auto c = channel (s, IK::snare, "Snare", 0, 0.8f);
              const auto p = pattern (s, x.french ? "Percussions" : "Percussion", 0xffc77d3b);
              s.patterns[(std::size_t) p].channelLoops.push_back ({ c, (int) (12 * stepT) });
          } },
        { "cut", Kind::song, { "Make one sound stop another", "Faire taire un son par un autre" },
          { "An open hat should stop when the closed one plays. Open the settings of a channel, go to its miscellaneous page and turn [[Cut itself]] on, or give two channels the same number in [[Cut group]]. It also keeps long 808 basses from piling up.",
            "Un charleston ouvert doit s'arrêter quand le fermé joue. Ouvrez les réglages d'un canal, allez dans la page des réglages divers et activez [[Cut itself]], ou donnez le même numéro à deux canaux dans [[Cut group]]. Cela évite aussi que de longues basses 808 s'empilent." },
          "", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return std::any_of (s.channels.begin(), s.channels.end(), [] (const ChannelDef& c) { return c.cutGroup > 0 && c.cutBy > 0; }); },
          [] (Song& s, X) {
              auto& c = s.channels[(std::size_t) channel (s, IK::hat, "Hat", 0, 0.8f)];
              c.cutGroup = c.cutBy = 1;
          } },
        { "swing", Kind::song, { "Swing some channels only", "Ne balancer que certains canaux" },
          { "Right-click the Kick and open [[Swing mix ({0})...]]. At 0 the kick stays straight while the hats swing around it. A groove needs something steady to lean on.",
            "Faites un clic droit sur Kick et ouvrez [[Swing mix ({0})...]]. À 0, la grosse caisse reste droite pendant que les charlestons balancent autour. Un groove a besoin d'un appui stable." },
          "", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return std::any_of (s.channels.begin(), s.channels.end(), [] (const ChannelDef& c) { return c.swingMix < 0.99f; }); },
          [] (Song& s, X) { s.channels[(std::size_t) channel (s, IK::kick, "Kick", 0, 0.8f)].swingMix = 0.0f; } },
        { "group", Kind::song, { "Sort the rack into groups", "Ranger le rack en groupes" },
          { "Select the four drums and press {{rack.groupSelected}}: call the group Drums. The box at the top of the rack then shows one group at a time. With thirty channels, you will only ever look at five.",
            "Sélectionnez les quatre percussions et appuyez sur {{rack.groupSelected}} : appelez le groupe Batterie. La case en haut du rack n'affiche alors qu'un groupe à la fois. Avec trente canaux, vous n'en regarderez jamais que cinq." },
          "rack.groupSelected|rack.filterNext|rack.zipSelected", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return std::any_of (s.channels.begin(), s.channels.end(), [] (const ChannelDef& c) { return c.group >= 0; }); },
          [] (Song& s, X x) {
              s.channelGroups.push_back (x.french ? "Batterie" : "Drums");
              for (auto& c : s.channels)
                  if (c.instrument == IK::kick || c.instrument == IK::clap || c.instrument == IK::hat || c.instrument == IK::snare)
                      c.group = (int) s.channelGroups.size() - 1;
          } },
    } });

    out.push_back ({ "notes2", 1, 18, { "Piano roll, further, and the Tracker", "Piano Roll, plus loin, et le Tracker" },
                     { "Chance, generators, note tools and a second way to see notes", "Hasard, générateurs, outils de notes et une autre façon de voir les notes" }, Project::course, {
        { "chance", Kind::song, { "Notes that play only sometimes", "Des notes qui ne jouent que parfois" },
          { "In the lane under the notes, choose [[Chance]] and lower a few hats or bells to about 60 %. LYNX draws again at each pass: eight bars no longer sound like one bar eight times.",
            "Dans la voie sous les notes, choisissez [[Chance]] et baissez quelques charlestons ou cloches vers 60 %. LYNX retire au sort à chaque passage : huit mesures ne sonnent plus comme une mesure jouée huit fois." },
          "", "panel:pianoRoll", "panel:pianoRoll", "", [] (S s, S) { return anyNote (s, [] (const Note& n) { return n.chance < 0.999f; }); },
          [] (Song& s, X x) {
              const auto c = bells (s, x);
              if (patternOf (s, IK::lynxModel) < 0)
                  writeBells (s, x);
              int i = 0;
              for (auto& n : s.patterns[(std::size_t) patternOf (s, IK::lynxModel)].notes.edit())
                  if (n.channel == c && i++ % 3 == 1)
                      n.chance = 0.6f;
          } },
        { "progression", Kind::you, { "Try whole chord progressions", "Essayer des progressions entières" },
          { "In an empty pattern, {{pianoRoll.chordProgression}} proposes complete progressions in your key. Use it when four chords have been going round for an hour: hear ten others in two minutes, keep one or none.",
            "Dans un pattern vide, {{pianoRoll.chordProgression}} propose des progressions complètes dans votre tonalité. Servez-vous-en quand quatre accords tournent depuis une heure : écoutez-en dix autres en deux minutes, gardez-en une ou aucune." },
          "pianoRoll.chordProgression", "panel:pianoRoll", "panel:pianoRoll" },
        { "riff", Kind::app, { "Start from a generated riff", "Partir d'un riff généré" },
          { "{{pianoRoll.riffMachine}} opens the Riff machine: it writes a riff step by step, from the rhythm to the levels. Roll the dice until one bar catches your ear, accept, then delete half of it.",
            "{{pianoRoll.riffMachine}} ouvre la Riff machine : elle écrit un riff étape par étape, du rythme aux niveaux. Lancez les dés jusqu'à ce qu'une mesure accroche votre oreille, acceptez, puis supprimez-en la moitié." },
          "pianoRoll.riffMachine", "panel:pianoRoll", "panel:pianoRoll", "action:pianoRoll.riffMachine" },
        { "tools", Kind::you, { "The note tools worth knowing", "Les outils de notes à connaître" },
          { "On a copy of the melody: {{pianoRoll.randomise}} varies levels, {{pianoRoll.flip}} mirrors a phrase, {{pianoRoll.limit}} keeps it in a key and a range, {{pianoRoll.chop}} chops a held chord into a rhythm. Try them one at a time, undoing in between.",
            "Sur une copie de la mélodie : {{pianoRoll.randomise}} varie les niveaux, {{pianoRoll.flip}} retourne une phrase, {{pianoRoll.limit}} la garde dans une tonalité et une étendue, {{pianoRoll.chop}} hache un accord tenu en rythme. Essayez-les un par un, en annulant entre chaque." },
          "pianoRoll.randomise|pianoRoll.flip|pianoRoll.limit|pianoRoll.chop", "panel:pianoRoll", "panel:pianoRoll" },
        { "stepedit", Kind::app, { "Enter notes one at a time", "Entrer les notes une par une" },
          { "{{record.stepEdit}} turns step edit on: with playback stopped, each key you play is written and the cursor moves on. It is the way to write a fast line you cannot play. Turn it off when you are done.",
            "{{record.stepEdit}} active la saisie pas à pas : à l'arrêt, chaque touche jouée s'écrit et le curseur avance. C'est la façon d'écrire une ligne rapide que l'on ne sait pas jouer. Désactivez-la ensuite." },
          "record.stepEdit|record.stepBack|record.stepSkip", "panel:pianoRoll", "panel:pianoRoll", "action:record.stepEdit" },
        { "tracker", Kind::app, { "See the same notes in the Tracker", "Voir les mêmes notes dans le Tracker" },
          { "{{view.tracker}} opens the Tracker: the same pattern as columns of text read from top to bottom. It is very fast at the keyboard for drums and chopped samples. What you type there appears in the Piano roll.",
            "{{view.tracker}} ouvre le Tracker : le même pattern en colonnes de texte, lues de haut en bas. Au clavier, c'est très rapide pour les percussions et les samples découpés. Ce que vous y tapez apparaît dans le Piano Roll." },
          "view.tracker", "action:view.tracker", "window:tracker", "shown:window:tracker" },
    } });

    out.push_back ({ "playlist2", 1, 20, { "Playlist, further", "Playlist, plus loin" },
                     { "Time, groups, versions, arrangements and the chord lane", "Temps, groupes, versions, arrangements et piste d'accords" }, Project::course, {
        { "time", Kind::you, { "Move time, not clips", "Déplacer le temps, pas les clips" },
          { "Drag on the ruler to select time. {{playlist.insertSpace}} opens a gap of that length on every track, {{playlist.deleteSpace}} removes it, {{playlist.duplicateTime}} repeats it. To double a chorus, select it and duplicate the time. Undo after trying.",
            "Glissez sur la règle pour sélectionner du temps. {{playlist.insertSpace}} ouvre un vide de cette durée sur toutes les pistes, {{playlist.deleteSpace}} l'enlève, {{playlist.duplicateTime}} le répète. Pour doubler un refrain, sélectionnez-le et dupliquez le temps. Annulez après l'essai." },
          "playlist.insertSpace|playlist.deleteSpace|playlist.duplicateTime", "panel:playlist", "panel:playlist" },
        { "ripple", Kind::app, { "Ripple editing", "L'édition en cascade" },
          { "With {{playlist.ripple}} on, deleting or shortening a clip pulls the later ones along. Handy to tighten a voice or a podcast, dangerous for a song you have already arranged: turn it off when you are done.",
            "Avec {{playlist.ripple}}, supprimer ou raccourcir un clip entraîne les suivants. Pratique pour resserrer une voix ou un podcast, risqué sur un morceau déjà arrangé : désactivez-la ensuite." },
          "playlist.ripple|playlist.rippleDelete", "panel:playlist", "panel:playlist", "action:playlist.ripple" },
        { "groups", Kind::song, { "Group the tracks", "Grouper les pistes" },
          { "Right-click the header of a track and choose [[Group with above track]]. A group folds into a thin row: {{playlist.collapseAllGroups}} folds them all, and the whole song fits on the screen.",
            "Faites un clic droit sur l'en-tête d'une piste et choisissez [[Group with above track]]. Un groupe se replie en une ligne fine : {{playlist.collapseAllGroups}} les replie tous, et tout le morceau tient à l'écran." },
          "playlist.collapseAllGroups|playlist.expandAllGroups", "panel:playlist", "panel:playlist", "", [] (S s, S) { return std::any_of (s.playlistTracks.begin(), s.playlistTracks.end(), [] (const PlaylistTrack& t) { return t.grouped; }); },
          [] (Song& s, X) {
              if (s.playlistTracks.size() < 2)
                  s.playlistTracks.resize (2);
              s.playlistTracks[1].grouped = true;
          } },
        { "versions", Kind::song, { "Two versions of one track", "Deux versions d'une même piste" },
          { "In the menu of a track, [[Track versions]] › [[New version]] keeps what is there and gives you a copy to change. Switch between them while the song plays. No more tracks called melody 2, melody 2 final, melody 3.",
            "Dans le menu d'une piste, [[Track versions]] › [[New version]] garde l'existant et vous donne une copie à modifier. Passez de l'une à l'autre pendant la lecture. Finies les pistes nommées mélodie 2, mélodie 2 finale, mélodie 3." },
          "", "panel:playlist", "panel:playlist", "", [] (S s, S) { return trackversions::any (s); },
          [] (Song& s, X x) {
              if (s.playlistTracks.size() < 4)
                  s.playlistTracks.resize (4);
              trackversions::add (s, 3, trackversions::Start::duplicate, "B", x.french ? "Première" : "First");
          } },
        { "arrangement", Kind::song, { "Try another structure safely", "Essayer une autre structure sans risque" },
          { "The arrangement box of the Playlist offers [[New arrangement]] and [[Clone this one]]. Clone, then start with the chorus or cut the intro in half. The first arrangement stays as it was, in the same project.",
            "La case d'arrangement de la Playlist propose [[New arrangement]] et [[Clone this one]]. Clonez, puis commencez par le refrain ou coupez l'intro en deux. Le premier arrangement reste intact, dans le même projet." },
          "", "panel:playlist", "panel:playlist", "", [] (S s, S) { return s.arrangements.size() >= 2; },
          [] (Song& s, X x) {
              const auto first = s.currentArrangement;
              s.addArrangement (x.french ? "Version courte" : "Short version", true);
              s.selectArrangement (first);
          } },
        { "chordlane", Kind::song, { "Write the chords above the song", "Écrire les accords au-dessus du morceau" },
          { "In the [[View]] menu of the Playlist, turn [[Chord lane]] on, then use [[Detect chords to the Chord lane]]. The harmony of the song is now readable at a glance, for you and for whoever plays with you.",
            "Dans le menu [[View]] de la Playlist, activez [[Chord lane]], puis utilisez [[Detect chords to the Chord lane]]. L'harmonie du morceau se lit alors d'un coup d'œil, pour vous et pour qui joue avec vous." },
          "tools.detectChords", "panel:playlist", "panel:playlist", "", [] (S s, S) { return ! s.chords().empty(); },
          [] (Song& s, X) {
              static const std::pair<int, int> four[] { { 9, 1 }, { 5, 0 }, { 0, 0 }, { 7, 0 } }; // Am F C G (quality 0 major, 1 minor)
              for (int b = 0; b < 24; ++b)
              {
                  SongChord c;
                  c.start = b * barT;
                  c.length = barT;
                  c.root = four[b % 4].first;
                  c.quality = four[b % 4].second;
                  c.uid = (std::uint64_t) b + 1;
                  s.chords().push_back (c);
              }
          } },
    } });

    out.push_back ({ "record", 1, 18, { "Record voice and instruments", "Enregistrer voix et instruments" },
                     { "Inputs, takes, comping and what you forgot to record", "Entrées, prises, montage de prises et ce que l'on a oublié d'enregistrer" }, Project::course, {
        { "input", Kind::you, { "Bring a microphone in", "Faire entrer un micro" },
          { "Select an insert of the Mixer and choose your input in the box above its effect slots, then arm it with the record light. Aim for peaks around -12 dB: too low can be raised, a clipped take cannot be saved. Wear headphones. No microphone? Read on, the functions are the same for MIDI.",
            "Choisissez un insert du Mixer et son entrée dans la case au-dessus des emplacements d'effets, puis armez-le avec le voyant d'enregistrement. Visez des crêtes vers -12 dB : trop faible se remonte, une prise saturée ne se rattrape pas. Mettez un casque. Pas de micro ? Lisez la suite, tout vaut aussi pour le MIDI." },
          "panel.mixer", "panel:mixer", "panel:mixer" },
        { "take", Kind::song, { "Record a clip", "Enregistrer un clip" },
          { "{{record.quickAudio}} arms and records at once; {{transport.record}} asks what to record, choose [[Audio, into the Playlist as an audio clip]]. Record a few words, a clap, anything: a sound from your room is worth more than a perfect pack.",
            "{{record.quickAudio}} arme et enregistre d'un coup ; {{transport.record}} demande quoi enregistrer, choisissez [[Audio, into the Playlist as an audio clip]]. Enregistrez quelques mots, un claquement de mains, n'importe quoi : un son de votre pièce vaut mieux qu'un pack parfait." },
          "record.quickAudio|transport.record", "panel:playlist", "tip:Record|id:toolbar.record|panel:toolbarOverflow", "", [] (S s, S before) { return clips (s, ClipKind::audio) > clips (before, ClipKind::audio); } },
        { "loop", Kind::you, { "Record several takes in a loop", "Enregistrer plusieurs prises en boucle" },
          { "Select four bars on the ruler, turn {{record.loop}} on and record: each pass goes on its own track, grouped. Sing it five times without stopping; the third is often the good one.",
            "Sélectionnez quatre mesures sur la règle, activez {{record.loop}} et enregistrez : chaque passage va sur sa propre piste, le tout groupé. Chantez cinq fois sans vous arrêter ; la troisième est souvent la bonne." },
          "record.loop|record.punch|record.countIn", "panel:playlist", "panel:playlist" },
        { "comp", Kind::you, { "Keep the best of each take", "Garder le meilleur de chaque prise" },
          { "In the menu of the group, [[Comp these takes]] turns the takes into lanes: swipe over the parts you want and LYNX joins them. [[Flatten comp]] keeps the result alone. Work phrase by phrase, not word by word.",
            "Dans le menu du groupe, [[Comp these takes]] transforme les prises en couloirs : balayez les passages voulus et LYNX les raccorde. [[Flatten comp]] ne garde que le résultat. Travaillez phrase par phrase, pas mot par mot." },
          "playlist.swipeSelectionToComp", "panel:playlist", "panel:playlist" },
        { "capture", Kind::app, { "Get back what you just played", "Récupérer ce que l'on vient de jouer" },
          { "You were trying things out, not recording, and it was good. {{record.captureMidi}} puts the notes you just played into the pattern. Remember this one: it saves songs.",
            "Vous cherchiez sans enregistrer, et c'était bien. {{record.captureMidi}} met dans le pattern les notes que vous venez de jouer. Retenez celle-ci : elle sauve des morceaux." },
          "record.captureMidi", "", "tip:Record|id:toolbar.record|panel:toolbarOverflow", "action:record.captureMidi" },
        { "clean", Kind::you, { "Clean a voice", "Nettoyer une voix" },
          { "In the menu of an insert, [[Clean voice]] sets up a complete chain: gate, low cut, compressor. Listen in the song, not alone. A voice that sounds thin alone often sits just right.",
            "Dans le menu d'un insert, [[Clean voice]] installe une chaîne complète : porte de bruit, coupe-bas, compresseur. Écoutez dans le morceau, pas en solo. Une voix qui paraît mince seule est souvent bien à sa place." },
          "", "panel:mixer", "panel:mixer" },
    } });

    out.push_back ({ "audio2", 1, 16, { "Audio editor and audio tools", "Éditeur audio et outils audio" },
                     { "Cut, clean, separate, convert", "Couper, nettoyer, séparer, convertir" }, Project::course, {
        { "editor", Kind::app, { "Open the audio editor", "Ouvrir l'éditeur audio" },
          { "[[Edit]] › [[Audio editor...]] opens it empty; the menu of an audio clip opens it on that clip. Drag over the waveform to select, then cut, silence or trim. The original file stays as it was until you save.",
            "[[Edit]] › [[Audio editor...]] l'ouvre vide ; le menu d'un clip audio l'ouvre sur ce clip. Glissez sur la forme d'onde pour sélectionner, puis coupez, rendez muet ou rognez. Le fichier d'origine ne change pas tant que vous n'enregistrez pas." },
          "view.audioEditor", "action:view.audioEditor", "", "action:view.audioEditor" },
        { "process", Kind::you, { "Normalize, fade, look at the spectrum", "Normaliser, fondre, regarder le spectre" },
          { "Try [[Normalize]], then a fade at each end, and press S for the spectrogram: a hum shows as a horizontal line, a click as a vertical one. Send the result back with [[Send to the Playlist as an audio clip]].",
            "Essayez [[Normalize]], puis un fondu à chaque bout, et appuyez sur S pour le spectrogramme : un ronflement se voit en ligne horizontale, un clic en ligne verticale. Renvoyez le résultat avec [[Send to the Playlist as an audio clip]]." },
          "", "action:view.audioEditor", "" },
        { "stems", Kind::you, { "Separate a finished track", "Séparer un morceau fini" },
          { "Select an audio clip, then [[Tools]] › [[Extract stems from sample]]: voice, drums, bass and the rest on separate tracks. The first use may need a download, and the computation takes time. Only publish what you have the rights to.",
            "Sélectionnez un clip audio, puis [[Tools]] › [[Extract stems from sample]] : voix, batterie, basse et le reste sur des pistes séparées. La première fois peut demander un téléchargement, et le calcul prend du temps. Ne publiez que ce dont vous avez les droits." },
          "tools.extractStems", "panel:playlist", "panel:playlist" },
        { "tomidi", Kind::you, { "Turn a sound into notes", "Transformer un son en notes" },
          { "Hum a bass line, select the clip and use [[Convert to MIDI]]. Put Tetra on the notes. Expect to correct a few: it is still faster than looking for the melody key by key.",
            "Fredonnez une ligne de basse, sélectionnez le clip et utilisez [[Convert to MIDI]]. Mettez Tetra sur les notes. Il y en aura quelques-unes à corriger : c'est tout de même plus rapide que de chercher la mélodie touche par touche." },
          "tools.convertToMidi", "panel:playlist", "panel:playlist" },
        { "warp", Kind::you, { "Bring a recording to the tempo", "Ramener un enregistrement au tempo" },
          { "{{playlist.stretchMode}} changes what dragging the edge of an audio clip does: it stretches instead of cutting. [[Fit to tempo]] does it from the tempo LYNX finds. For a take that wavers, stretch markers fix one beat at a time.",
            "{{playlist.stretchMode}} change l'effet du bord d'un clip audio : il étire au lieu de couper. [[Fit to tempo]] le fait à partir du tempo trouvé par LYNX. Pour une prise qui flotte, les marqueurs d'étirement corrigent un temps à la fois." },
          "playlist.stretchMode|playlist.addStretchMarker", "panel:playlist", "panel:playlist" },
    } });

    out.push_back ({ "clips", 1, 20, { "The Clip-launch layout", "La disposition Clip-launch" },
                     { "Play the song as a grid of clips and scenes", "Jouer le morceau comme une grille de clips et de scènes" }, Project::course, {
        { "layout", Kind::app, { "Change the view, not the song", "Changer de vue, pas de morceau" },
          { "Choose [[View]] › [[Layout]] › [[Clip-launch (Ableton Live)]]. The project is the same, seen in another way: tracks as columns, scenes as rows. The course goes on in this layout until the end of the chapter.",
            "Choisissez [[View]] › [[Layout]] › [[Clip-launch (Ableton Live)]]. Le projet est le même, vu autrement : les pistes en colonnes, les scènes en lignes. Le parcours continue dans cette disposition jusqu'à la fin du chapitre." },
          "", "layout:clipLaunch", "", "layout:clipLaunch" },
        { "slots", Kind::song, { "Fill the first scene", "Remplir la première scène" },
          { "Right-click an empty slot and choose [[Put a pattern here]]. Fill one row with the beat, the bass and the chords: a row is a scene, a moment of the song.",
            "Faites un clic droit sur une case vide et choisissez [[Put a pattern here]]. Remplissez une ligne avec le beat, la basse et les accords : une ligne est une scène, un moment du morceau." },
          "", "panel:clipGrid", "panel:clipGrid|panel:playlist", "", [] (S s, S) { return gridClips (s) >= 3; },
          [] (Song& s, X) {
              int track = 0;
              for (const auto p : filledPatterns (s))
                  if (track < 4)
                      launcher::setClip (s, track++, 0, patternClip (p, 0, 0, 4));
          } },
        { "launch", Kind::app, { "Launch a scene", "Lancer une scène" },
          { "Click the triangle of the scene in the [[Scenes]] column. Clips start together, on the next bar, thanks to [[Launch quantization]]. Then stop one clip with a stop button: this is arranging by playing.",
            "Cliquez sur le triangle de la scène dans la colonne [[Scenes]]. Les clips partent ensemble, à la mesure suivante, grâce à [[Launch quantization]]. Arrêtez ensuite un clip avec un bouton d'arrêt : c'est arranger en jouant." },
          "", "panel:clipGrid", "panel:clipGrid|panel:playlist", "playing" },
        { "scenes", Kind::song, { "Make a second scene", "Créer une deuxième scène" },
          { "While a good combination plays, [[Capture and insert scene]] keeps it as a new row. Or right-click the Scenes column and choose [[Insert scene]]. Name them: Intro, Verse, Chorus.",
            "Quand une bonne combinaison joue, [[Capture and insert scene]] la garde dans une nouvelle ligne. Ou clic droit sur la colonne Scènes, puis [[Insert scene]]. Nommez-les : Intro, Couplet, Refrain." },
          "", "panel:clipGrid", "panel:clipGrid|panel:playlist", "", [] (S s, S) { return s.clipGrid && s.clipGrid->scenes.size() >= 2 && gridClips (s) >= 4; },
          [] (Song& s, X) {
              int track = 0;
              for (const auto p : filledPatterns (s))
                  if (track < 6)
                  {
                      if (track % 2 == 1 || track > 3)
                          launcher::setClip (s, track, 1, patternClip (p, 0, 0, 4));
                      ++track;
                  }
          } },
        { "follow", Kind::song, { "Let clips follow each other", "Laisser les clips s'enchaîner" },
          { "In the menu of a clip, open [[Follow action]] and choose what comes after it: the next clip, another one, any one. With a chance on each, the grid improvises within your limits.",
            "Dans le menu d'un clip, ouvrez [[Follow action]] et choisissez ce qui vient après : le clip suivant, un autre, n'importe lequel. Avec une probabilité pour chacun, la grille improvise dans vos limites." },
          "", "panel:clipGrid", "panel:clipGrid|panel:playlist", "", [] (S s, S) {
              return s.clipGrid && std::any_of (s.clipGrid->clips.begin(), s.clipGrid->clips.end(), [&s] (const Clip& c) {
                  return c.length > 0 && c.gridSlot >= 0 && c.gridSlot < (int) s.clipGrid->slots.size() && s.clipGrid->slots[(std::size_t) c.gridSlot].follow.enabled;
              });
          },
          [] (Song& s, X) {
              if (gridClips (s) == 0)
                  for (const auto p : filledPatterns (s))
                      if (launcher::setClip (s, 0, 0, patternClip (p, 0, 0, 4)) >= 0)
                          break;
              if (s.clipGrid)
                  for (auto& c : s.clipGrid->clips)
                      if (c.length > 0 && c.gridSlot >= 0)
                      {
                          s.clipGrid->slots[(std::size_t) c.gridSlot].follow.enabled = true;
                          return;
                      }
          } },
        { "detail", Kind::app, { "The detail view", "La vue de détail" },
          { "{{view.detailToggle}} shows the detail view at the bottom, {{view.detailSwitch}} goes from the clip (its notes, its loop) to the devices of the track (its instrument and effects, in a row). Almost everything is done from here.",
            "{{view.detailToggle}} affiche la vue de détail en bas, {{view.detailSwitch}} passe du clip (ses notes, sa boucle) aux appareils de la piste (son instrument et ses effets, en ligne). Presque tout se fait d'ici." },
          "view.detailToggle|view.detailSwitch", "action:view.detailToggle", "", "action:view.detailToggle|action:view.detailSwitch|action:view.detailClip|action:view.detailDevices" },
        { "back", Kind::app, { "Back to the timeline", "Revenir à la ligne du temps" },
          { "[[Back to Playlist]] gives the tracks back to the arrangement. Then return to [[Pattern (FL Studio)]] in [[View]] › [[Layout]]. The grid stays in the project: you can switch whenever you like.",
            "[[Back to Playlist]] rend les pistes à l'arrangement. Revenez ensuite à [[Pattern (FL Studio)]] dans [[View]] › [[Layout]]. La grille reste dans le projet : changez de vue quand vous voulez." },
          "", "layout:pattern", "", "layout:pattern" },
    } });

    out.push_back ({ "control", 1, 18, { "Modulation and control", "Modulation et contrôle" },
                     { "Macros, events, MIDI knobs and Patcher", "Macros, événements, boutons MIDI et Patcher" }, Project::course, {
        { "modulators", Kind::app, { "The table of modulators", "La table des modulateurs" },
          { "[[Tools]] › [[Modulators...]] lists everything that moves: LFOs, envelopes, followers and macros, with their targets and depths. When a knob moves and you no longer know why, look here.",
            "[[Tools]] › [[Modulators...]] liste tout ce qui bouge : LFO, enveloppes, suiveurs et macros, avec leurs cibles et leurs profondeurs. Quand un bouton bouge sans que vous sachiez pourquoi, regardez ici." },
          "", "window:modulators", "id:modulators.list", "shown:id:modulators.list" },
        { "macro", Kind::song, { "One knob for several", "Un bouton pour plusieurs" },
          { "Add a [[Macro]] and give it two targets, for instance the pan of the bells and the volume of the chords. One gesture now changes a whole colour: ideal for a transition.",
            "Ajoutez une [[Macro]] et donnez-lui deux cibles, par exemple le panoramique des cloches et le volume des accords. Un seul geste change alors toute une couleur : idéal pour une transition." },
          "", "window:modulators", "id:modulators.list", "", [] (S s, S) { return std::any_of (s.modulators.begin(), s.modulators.end(), [] (const Modulator& m) { return m.kind == ModKind::macro && m.routes.size() >= 2; }); },
          [] (Song& s, X x) {
              auto m = Modulator::make (ModKind::macro);
              m.name = x.french ? "Ouverture" : "Opening";
              m.routes.push_back ({ { AutomationTargetKind::channelPan, bells (s, x), 0, 0 }, 0.4f });
              m.routes.push_back ({ { AutomationTargetKind::channelVolume, chords (s, x), 0, 0 }, 0.25f });
              s.modulators.push_back (std::move (m));
          } },
        { "events", Kind::song, { "Automation inside a pattern", "De l'automation dans un pattern" },
          { "Right-click the volume knob of a channel and choose [[Edit events in the pattern]]. What you draw belongs to the pattern and comes back each time it plays; an automation clip, on the other hand, lives once in the song.",
            "Faites un clic droit sur le volume d'un canal et choisissez [[Edit events in the pattern]]. Ce que vous dessinez appartient au pattern et revient chaque fois qu'il joue ; un clip d'automation, lui, vit une seule fois dans le morceau." },
          "", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return std::any_of (s.patterns.begin(), s.patterns.end(), [] (const Pattern& p) { return std::any_of (p.events.begin(), p.events.end(), [] (const PatternEvents& e) { return ! e.events.empty(); }); }); },
          [] (Song& s, X x) {
              const auto c = lead (s);
              if (patternOf (s, IK::synth) < 0)
                  writeMelody (s, x);
              PatternEvents e;
              e.target = { AutomationTargetKind::channelPan, c, 0, 0 };
              e.events = { { 0, 0.4f }, { barT, 0.6f }, { 2 * barT, 0.4f }, { 3 * barT, 0.6f } };
              s.patterns[(std::size_t) patternOf (s, IK::synth)].events.push_back (e);
          } },
        { "link", Kind::you, { "Link a real knob", "Relier un vrai bouton" },
          { "Right-click a control, choose [[Quick link: move a knob on the controller (LYNX)]] and turn a knob on your MIDI keyboard: linked. No controller? Skip this step, macros and the mouse do the same work.",
            "Faites un clic droit sur un réglage, choisissez [[Quick link: move a knob on the controller (LYNX)]] et tournez un bouton de votre clavier MIDI : c'est relié. Pas de contrôleur ? Passez, les macros et la souris font le même travail." },
          "", "", "" },
        { "patcher", Kind::song, { "Build an instrument in Patcher", "Construire un instrument dans Patcher" },
          { "Add a channel with Patcher: a canvas where instruments and effects are boxes joined by wires. Put two synths in it and one reverb after them, and save the whole as a single preset.",
            "Ajoutez un canal Patcher : une toile où instruments et effets sont des boîtes reliées par des câbles. Mettez-y deux synthés et une réverbe après eux, puis enregistrez le tout comme un seul preset." },
          "view.pluginPicker", "panel:channelRack", "panel:channelRack", "", [] (S s, S) {
              return find (s, IK::patcher) >= 0 || anyEffect (s, [] (const EffectSlot& fx, int) { return fx.kind == EK::patcher; });
          },
          [] (Song& s, X) { channel (s, IK::patcher, "Patcher", 0xff777f8c); } },
    } });

    out.push_back ({ "mix2", 1, 20, { "Mixing, further", "Mixer, plus loin" },
                     { "Buses, VCA, snapshots, reference and processor load", "Bus, VCA, instantanés, référence et charge du processeur" }, Project::course, {
        { "bus", Kind::song, { "Drums on one bus", "La batterie sur un bus" },
          { "Select the drum inserts and choose [[Create submix...]]. They now go through one insert: one fader for the balance, one compressor to glue them.",
            "Sélectionnez les inserts de la batterie et choisissez [[Create submix...]]. Ils passent désormais par un seul insert : un fader pour l'équilibre, un compresseur pour les souder." },
          "panel.mixer", "panel:mixer", "panel:mixer", "", [] (S s, S) { return buses (s) >= 1; }, [] (Song& s, X x) { makeBuses (s, x); } },
        { "vca", Kind::song, { "A VCA for what has no bus", "Un VCA pour ce qui n'a pas de bus" },
          { "Select several inserts and choose [[New VCA from selected]]. A VCA is a remote control: it moves their faders together without carrying any sound, and leaves their sends in proportion.",
            "Sélectionnez plusieurs inserts et choisissez [[New VCA from selected]]. Un VCA est une télécommande : il bouge leurs faders ensemble sans faire passer de son, et garde les envois en proportion." },
          "", "panel:mixer", "panel:mixer", "", [] (S s, S) { return std::any_of (s.vcas.begin(), s.vcas.end(), [] (const Vca& v) { return v.members.size() >= 2; }); },
          [] (Song& s, X x) {
              Vca v;
              v.name = x.french ? "Harmonie" : "Harmony";
              v.members = { insertFor (s, chords (s, x)), insertFor (s, bells (s, x)) };
              std::sort (v.members.begin(), v.members.end());
              s.vcas.push_back (std::move (v));
          } },
        { "snapshot", Kind::song, { "Photograph the mix", "Photographier le mix" },
          { "In the menu of the Mixer, [[Mix snapshots (LYNX)]] keeps the state of all faders and effects. Take one, change the mix for ten minutes, take another, and compare. Often the first one wins, and now you know.",
            "Dans le menu du Mixer, [[Mix snapshots (LYNX)]] garde l'état de tous les faders et effets. Prenez-en un, changez le mix pendant dix minutes, prenez-en un autre et comparez. Souvent le premier gagne, et maintenant vous le savez." },
          "", "panel:mixer", "panel:mixer", "", [] (S s, S) { return ! s.mixSnapshots.empty(); }, [] (Song& s, X) { mixsnap::take (s); } },
        { "reference", Kind::app, { "Compare with a record you like", "Comparer à un disque que l'on aime" },
          { "[[Tools]] › [[Reference match...]] loads a finished track and shows where yours differs: tone, loudness, width. Use it to notice that you have twice the bass, not to copy a curve.",
            "[[Tools]] › [[Reference match...]] charge un morceau fini et montre en quoi le vôtre diffère : timbre, sonie, largeur. Servez-vous-en pour découvrir que vous avez deux fois trop de grave, pas pour copier une courbe." },
          "", "window:referenceMatch", "window:referenceMatch", "shown:window:referenceMatch" },
        { "monitor", Kind::app, { "Find what is heavy", "Trouver ce qui est lourd" },
          { "[[Plugin performance monitor...]] ranks instruments and effects by the processor time they take. Freeze the first of the list, and the crackling stops without touching the buffer.",
            "[[Plugin performance monitor...]] classe instruments et effets par temps de processeur. Figez le premier de la liste : les craquements cessent sans toucher au tampon." },
          "", "window:plugin-monitor", "window:plugin-monitor", "shown:window:plugin-monitor" },
        { "bypass", Kind::you, { "Listen without the effects", "Écouter sans les effets" },
          { "Switch the effects of an insert off and on again at the same loudness. If it is not better with, remove it. Then lower your monitors until you can talk over the music: if the balance holds that quiet, it holds.",
            "Coupez puis remettez les effets d'un insert, à niveau égal. Si ce n'est pas mieux avec, enlevez-les. Baissez ensuite vos enceintes jusqu'à pouvoir parler par-dessus : si l'équilibre tient à ce niveau, il tient." },
          "mixer.soloSelected|mixer.altSoloSelected", "panel:mixer", "panel:mixer" },
    } });

    out.push_back ({ "windows", 1, 16, { "The other windows", "Les autres fenêtres" },
                     { "Notes, project picker, tools guide, screen layouts and the Simple layout", "Notes, sélecteur de projet, guide des outils, écrans et disposition Simple" }, Project::course, {
        { "guide", Kind::app, { "The tools guide", "Le guide des outils" },
          { "[[Help]] › [[Tools guide...]] describes every tool of LYNX in a few lines and shows you where it is. This course gives you a path; the guide is your dictionary.",
            "[[Help]] › [[Tools guide...]] décrit chaque outil de LYNX en quelques lignes et vous montre où il est. Ce parcours vous donne un chemin ; le guide est votre dictionnaire." },
          "help.toolsGuide", "action:help.toolsGuide", "window:toolsGuide", "action:help.toolsGuide|shown:window:toolsGuide" },
        { "notes", Kind::app, { "Notes and lyrics", "Notes et paroles" },
          { "{{view.notes}} opens the notes of the project, {{view.lyrics}} the lyrics. Write what remains to be done when you stop for the day: tomorrow you will start in one minute.",
            "{{view.notes}} ouvre les notes du projet, {{view.lyrics}} les paroles. Écrivez ce qui reste à faire quand vous arrêtez : demain, vous reprendrez en une minute." },
          "view.notes|view.lyrics", "action:view.notes", "window:notes|id:notesDock|window:lyrics|id:lyricsDock", "action:view.notes|action:view.lyrics" },
        { "picker", Kind::app, { "The project picker", "Le sélecteur de projet" },
          { "{{view.projectPicker}} shows all patterns, channels, inserts and clips of the project on one screen. In a large project it is the fastest way to jump somewhere.",
            "{{view.projectPicker}} montre tous les patterns, canaux, inserts et clips du projet sur un seul écran. Dans un grand projet, c'est la façon la plus rapide d'aller quelque part." },
          "view.projectPicker", "action:view.projectPicker", "", "action:view.projectPicker" },
        { "info", Kind::song, { "Sign the song", "Signer le morceau" },
          { "{{view.projectInfo}} opens the information of the project: title, author, genre and comments. They go into the exported files.",
            "{{view.projectInfo}} ouvre les informations du projet : titre, auteur, genre et commentaires. Elles vont dans les fichiers exportés." },
          "view.projectInfo", "action:view.projectInfo", "window:settings", "", [] (S s, S before) { return ! s.info.title.empty() && (! s.info.genre.empty() || s.info.title != before.info.title); },
          [] (Song& s, X x) {
              s.info.title = x.french ? "Première lueur" : "First Light";
              s.info.genre = "Electronic";
          } },
        { "touch", Kind::app, { "Touch keyboard", "Clavier tactile" },
          { "{{view.touchKeyboard}} shows a piano on the screen, for a touch screen or just to try a note with the mouse.",
            "{{view.touchKeyboard}} affiche un piano à l'écran, pour un écran tactile ou simplement pour essayer une note à la souris." },
          "view.touchKeyboard", "action:view.touchKeyboard", "window:touch-keyboard", "action:view.touchKeyboard" },
        { "screens", Kind::you, { "Save your screens", "Enregistrer ses écrans" },
          { "Arrange the windows as you like for writing, then [[View]] › [[Save layout as...]]. Do the same for mixing. [[Load layout]] brings either back, and {{view.closeWindows}} clears the screen.",
            "Disposez les fenêtres à votre goût pour composer, puis [[View]] › [[Save layout as...]]. Faites de même pour mixer. [[Load layout]] rappelle l'un ou l'autre, et {{view.closeWindows}} vide l'écran." },
          "view.closeWindows", "", "" },
        { "simple", Kind::app, { "A look at the Simple layout", "Un coup d'œil à la disposition Simple" },
          { "[[View]] › [[Layout]] › [[Simple (BandLab)]] keeps one list of tracks and a few large buttons. Good for recording an idea quickly or for showing music to a child. Go back to [[Pattern (FL Studio)]] the same way.",
            "[[View]] › [[Layout]] › [[Simple (BandLab)]] ne garde qu'une liste de pistes et quelques grands boutons. Bien pour enregistrer vite une idée ou faire découvrir la musique à un enfant. Revenez à [[Pattern (FL Studio)]] de la même façon." },
          "", "layout:simple", "", "layout:simple" },
    } });

    return out;
}
} // namespace lynx::course
