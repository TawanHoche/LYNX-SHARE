// The LYNX course, part 3: a way of working from the first idea to the archived song, on a song of the user's own, then the
// final test (core/Course.h). The edits behind "Do it for me" here only prepare things (parts, buses): the music is the user's.

#include "core/CourseSong.h"

namespace lynx::course
{
using namespace song;

std::vector<Chapter> methodChapters()
{
    using S = const Song&;
    using X = const EditContext&;
    std::vector<Chapter> out;

    out.push_back ({ "template", 2, 15, { "The method, and your template", "La méthode, et votre modèle" },
                     { "Six stages, one view for each, and a project that starts ready", "Six étapes, une vue pour chacune, et un projet prêt à démarrer" }, Project::fresh, {
        { "method", Kind::you, { "Six stages, never two at once", "Six étapes, jamais deux à la fois" },
          { "1. Capture the idea: Piano roll and recording. 2. Core loop: Channel rack. 3. Variations: clip grid. 4. Structure: Playlist. 5. Mix: Mixer. 6. Finish: export and archive. Most unfinished songs died from mixing at stage 2. This is one way to work among others: keep what helps you.",
            "1. Capturer l'idée : Piano Roll et enregistrement. 2. Boucle centrale : Channel Rack. 3. Variations : grille de clips. 4. Structure : Playlist. 5. Mix : Mixer. 6. Finition : export et archive. La plupart des morceaux inachevés sont morts d'un mixage commencé à l'étape 2. C'est une méthode parmi d'autres : gardez ce qui vous aide." },
          "", "", "" },
        { "sounds", Kind::song, { "Your starting sounds", "Vos sons de départ" },
          { "Part 3 is about a new song, yours. Put in this empty project the instruments you reach for first: drums, one bass, one chord sound, one lead. Six to eight channels, no more. The aim is to play within a minute of opening LYNX.",
            "La partie 3 porte sur un nouveau morceau, le vôtre. Mettez dans ce projet vide les instruments que vous prenez en premier : percussions, une basse, un son d'accords, un son mélodique. Six à huit canaux, pas plus. Le but : jouer moins d'une minute après avoir ouvert LYNX." },
          "view.pluginPicker", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return s.channels.size() >= 7; },
          [] (Song& s, X x) {
              bass (s);
              chords (s, x);
              bells (s, x);
          } },
        { "buses", Kind::song, { "Buses ready in advance", "Des bus prêts d'avance" },
          { "Give every channel an insert ({{rack.sendToInserts}}), then make at least two submixes, drums and music, with [[Create submix...]]. Add a reverb on its own insert too. What you set up once here, you will not set up again.",
            "Donnez un insert à chaque canal ({{rack.sendToInserts}}), puis créez au moins deux sous-mix, batterie et musique, avec [[Create submix...]]. Ajoutez aussi une réverbe sur son propre insert. Ce que vous réglez une fois ici ne sera plus à refaire." },
          "rack.selectAll|rack.sendToInserts", "panel:mixer", "panel:mixer", "", [] (S s, S) { return buses (s) >= 2; }, [] (Song& s, X x) { makeBuses (s, x); } },
        { "colours", Kind::you, { "One color per family", "Une couleur par famille" },
          { "Red for drums, blue for bass, violet for harmony, green for melody: your own code, but always the same. Rename and color channels with {{rack.rename}}, patterns with {{pattern.rename}}, inserts with {{mixer.rename}}. In six months, you will read your projects at a glance.",
            "Rouge pour les percussions, bleu pour la basse, violet pour l'harmonie, vert pour la mélodie : votre propre code, mais toujours le même. Renommez et colorez les canaux avec {{rack.rename}}, les patterns avec {{pattern.rename}}, les inserts avec {{mixer.rename}}. Dans six mois, vous lirez vos projets d'un coup d'œil." },
          "rack.rename|pattern.rename|mixer.rename", "panel:channelRack", "panel:channelRack" },
        { "save", Kind::you, { "Save it as your template", "L'enregistrer comme modèle" },
          { "[[File]] › [[Save as template...]] and give it your name. [[New from template]] will open a copy of it, never the original. Improve it after each finished song, not during one.",
            "[[File]] › [[Save as template...]], et donnez-lui votre nom. [[New from template]] en ouvrira une copie, jamais l'original. Améliorez-le après chaque morceau fini, pas pendant." },
          "", "", "tip:Save project|panel:toolbarOverflow" },
    } });

    out.push_back ({ "idea", 2, 25, { "Stage 1 and 2: the idea and the core loop", "Étapes 1 et 2 : l'idée et la boucle centrale" },
                     { "From a blank page to eight bars you want to hear again", "De la page blanche à huit mesures que l'on veut réentendre" }, Project::own, {
        { "brief", Kind::app, { "Three lines before the first note", "Trois lignes avant la première note" },
          { "Open the notes ({{view.notes}}) and write three lines: the mood, a tempo and a key, one record to aim at. When you hesitate later, these lines decide for you.",
            "Ouvrez les notes ({{view.notes}}) et écrivez trois lignes : l'ambiance, un tempo et une tonalité, un disque de référence. Quand vous hésiterez plus tard, ces lignes décideront pour vous." },
          "view.notes", "action:view.notes", "window:notes|id:notesDock", "action:view.notes|shown:window:notes|shown:id:notesDock" },
        { "capture", Kind::song, { "Capture without judging", "Capturer sans juger" },
          { "Give yourself ten minutes. Play over a metronome, hum, tap. {{record.captureMidi}} brings back what you did not record, {{record.quickAudio}} takes your voice. One rule: nothing is erased, nothing is mixed. Put at least eight notes down.",
            "Donnez-vous dix minutes. Jouez sur un métronome, fredonnez, tapotez. {{record.captureMidi}} rattrape ce que vous n'avez pas enregistré, {{record.quickAudio}} prend votre voix. Une règle : on n'efface rien, on ne mixe rien. Posez au moins huit notes." },
          "record.captureMidi|record.quickAudio|transport.metronome", "panel:pianoRoll", "panel:pianoRoll", "", [] (S s, S before) { return noteCount (s) >= noteCount (before) + 8 || clips (s, ClipKind::audio) > clips (before, ClipKind::audio); } },
        { "choose", Kind::you, { "Choose one idea", "Choisir une idée" },
          { "Listen again to everything and keep only one, the one you sing without thinking. Rename its pattern Main idea. The others stay in the project: they may become the bridge.",
            "Réécoutez tout et n'en gardez qu'une, celle que vous chantez sans y penser. Renommez son pattern Idée principale. Les autres restent dans le projet : elles deviendront peut-être le pont." },
          "pattern.rename|pattern.next|pattern.previous", "", "tip:Pattern|panel:toolbarOverflow" },
        { "loop", Kind::song, { "Build the core loop", "Construire la boucle centrale" },
          { "Make the fullest moment of the song first, its chorus: rhythm, bass, harmony, melody, in separate patterns. Four parts that answer each other are enough. If a part adds nothing when you mute it, delete it.",
            "Faites d'abord le moment le plus plein du morceau, son refrain : rythme, basse, harmonie, mélodie, dans des patterns séparés. Quatre parties qui se répondent suffisent. Si une partie coupée ne manque pas, supprimez-la." },
          "pattern.nextEmpty|panel.channelRack|panel.pianoRoll", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return filledPatterns (s).size() >= 4; } },
        { "version", Kind::app, { "Close the stage", "Clore l'étape" },
          { "{{file.saveNewVersion}} marks the end of a stage. If the next one goes wrong, you come back here. Then leave the room for ten minutes: your ears will tell you if the loop holds.",
            "{{file.saveNewVersion}} marque la fin d'une étape. Si la suivante tourne mal, vous revenez ici. Quittez ensuite la pièce dix minutes : vos oreilles vous diront si la boucle tient." },
          "file.saveNewVersion", "action:file.saveNewVersion", "tip:Save project|panel:toolbarOverflow", "action:file.saveNewVersion" },
    } });

    out.push_back ({ "variations", 2, 25, { "Stage 3: variations in the grid", "Étape 3 : les variations dans la grille" },
                     { "One loop becomes four moments", "Une boucle devient quatre moments" }, Project::own, {
        { "grid", Kind::app, { "Go to the clip grid", "Passer à la grille de clips" },
          { "Switch to [[Clip-launch (Ableton Live)]] in [[View]] › [[Layout]]. The timeline asks: what comes next? The grid asks: what goes with what? At this stage, the second question is the right one.",
            "Passez à [[Clip-launch (Ableton Live)]] dans [[View]] › [[Layout]]. La ligne du temps demande : que vient-il ensuite ? La grille demande : qu'est-ce qui va avec quoi ? À cette étape, la deuxième question est la bonne." },
          "", "layout:clipLaunch", "", "layout:clipLaunch" },
        { "chorus", Kind::song, { "The full scene first", "D'abord la scène pleine" },
          { "Put your four parts in one row and name the scene Chorus with [[Rename scene...]]. It is your top: everything else will be made by taking away from it.",
            "Mettez vos quatre parties sur une ligne et nommez la scène Refrain avec [[Rename scene...]]. C'est votre sommet : tout le reste se fera en lui retirant quelque chose." },
          "", "panel:clipGrid", "panel:clipGrid|panel:playlist", "", [] (S s, S) { return gridClips (s) >= 4; } },
        { "scenes", Kind::song, { "Three other scenes", "Trois autres scènes" },
          { "Make Intro (one or two parts), Verse (without the melody) and Bridge (one of the ideas you put aside). Launch them in any order and write down in the notes the order that works.",
            "Créez Intro (une ou deux parties), Couplet (sans la mélodie) et Pont (une des idées mises de côté). Lancez-les dans n'importe quel ordre et écrivez dans les notes celui qui fonctionne." },
          "view.notes", "panel:clipGrid", "panel:clipGrid|panel:playlist", "", [] (S s, S) {
              if (! s.clipGrid)
                  return false;
              std::set<int> scenes;
              for (const auto& c : s.clipGrid->clips)
                  if (c.length > 0 && c.gridSlot >= 0 && c.gridSlot < (int) s.clipGrid->slots.size())
                      scenes.insert (s.clipGrid->slots[(std::size_t) c.gridSlot].scene);
              return scenes.size() >= 4;
          } },
        { "vary", Kind::you, { "Vary, do not add", "Varier, pas ajouter" },
          { "For each part, clone the pattern and change one thing: an octave ({{pianoRoll.octaveUp}}), half the notes, another rhythm, a chance on some hits. The ear likes to recognise before being surprised.",
            "Pour chaque partie, clonez le pattern et changez une seule chose : une octave ({{pianoRoll.octaveUp}}), moitié moins de notes, un autre rythme, du hasard sur certains coups. L'oreille aime reconnaître avant d'être surprise." },
          "pattern.clone|pianoRoll.octaveUp|pianoRoll.octaveDown", "panel:pianoRoll", "panel:pianoRoll" },
        { "perform", Kind::app, { "Play the song once", "Jouer le morceau une fois" },
          { "Launch your scenes in the order you noted, by feel, without stopping. Note where you got bored and where you wanted more: that is your structure, found by ear.",
            "Lancez vos scènes dans l'ordre noté, à l'instinct, sans vous arrêter. Notez où vous vous ennuyez et où vous en voulez encore : voilà votre structure, trouvée à l'oreille." },
          "", "panel:clipGrid", "panel:clipGrid|panel:playlist", "playing" },
    } });

    out.push_back ({ "structure", 2, 30, { "Stage 4: the structure", "Étape 4 : la structure" },
                     { "Sections, energy and transitions in the Playlist", "Sections, énergie et transitions dans la Playlist" }, Project::own, {
        { "back", Kind::app, { "Back to the timeline", "Revenir à la ligne du temps" },
          { "Return to [[Pattern (FL Studio)]] in [[View]] › [[Layout]] and open the Playlist ({{panel.playlist}}).",
            "Revenez à [[Pattern (FL Studio)]] dans [[View]] › [[Layout]] et ouvrez la Playlist ({{panel.playlist}})." },
          "panel.playlist", "layout:pattern", "", "layout:pattern" },
        { "sections", Kind::song, { "Draw the plan before the clips", "Dessiner le plan avant les clips" },
          { "Turn [[Sections lane]] on and lay down empty sections: Intro 4 bars, Verse 8, Chorus 8, Outro 4, or your own order. Deciding on the length of a song takes five minutes on a plan and a whole evening with clips.",
            "Activez [[Sections lane]] et posez des sections vides : Intro 4 mesures, Couplet 8, Refrain 8, Outro 4, ou votre propre ordre. Décider de la longueur d'un morceau prend cinq minutes sur un plan, et une soirée avec des clips." },
          "", "panel:playlist", "panel:playlist", "", [] (S s, S) { return song::parts (s) >= 4; }, [] (Song& s, X x) { sectionsOver (s, x); } },
        { "fill", Kind::song, { "Fill it from the scenes", "Le remplir à partir des scènes" },
          { "Paint each section with the patterns of its scene. Go fast and stay rough: the whole song from start to end first, details after. Aim for at least 24 bars.",
            "Peignez chaque section avec les patterns de sa scène. Allez vite et restez grossier : d'abord le morceau entier du début à la fin, les détails ensuite. Visez au moins 24 mesures." },
          "playlist.tool.brush|playlist.duplicate|playlist.duplicateTime", "panel:playlist", "panel:playlist", "", [] (S s, S) { return songEnd (s) >= 24 * barT && patternsPlaced (s) >= 4; } },
        { "energy", Kind::you, { "Read the energy", "Lire l'énergie" },
          { "Zoom out ({{playlist.zoomAll}}) and look at how many tracks play in each section. If the picture is a full rectangle, nothing can rise. Take parts out of the verse until the chorus arrives like a door opening.",
            "Dézoomez ({{playlist.zoomAll}}) et regardez combien de pistes jouent dans chaque section. Si l'image est un rectangle plein, rien ne peut monter. Retirez des parties au couplet jusqu'à ce que le refrain arrive comme une porte qui s'ouvre." },
          "playlist.zoomAll|playlist.tool.mute", "panel:playlist", "panel:playlist" },
        { "transitions", Kind::song, { "One gesture at each border", "Un geste à chaque frontière" },
          { "Between two sections, do at least one thing: a drum fill, a beat of silence, a reversed sound, a filter that opens. Add at least one automation clip or one reversed clip.",
            "Entre deux sections, faites au moins une chose : une relance de batterie, un temps de silence, un son inversé, un filtre qui s'ouvre. Ajoutez au moins un clip d'automation ou un clip inversé." },
          "playlist.reverseClips", "panel:playlist", "panel:playlist", "", [] (S s, S) {
              return clips (s, ClipKind::automation) > 0 || anyClip (s, [] (const Clip& c) { return c.reversed; });
          } },
        { "second", Kind::you, { "Test a bolder version", "Tester une version plus osée" },
          { "Clone the arrangement and remove a quarter of the song. Listen to both tomorrow, not today. Keep the shorter one if you cannot say what is missing. Then {{file.saveNewVersion}}.",
            "Clonez l'arrangement et retirez un quart du morceau. Écoutez les deux demain, pas aujourd'hui. Gardez le plus court si vous ne savez pas dire ce qui manque. Puis {{file.saveNewVersion}}." },
          "file.saveNewVersion", "panel:playlist", "panel:playlist" },
    } });

    out.push_back ({ "mixday", 2, 30, { "Stage 5: the mix, on another day", "Étape 5 : le mix, un autre jour" },
                     { "A fixed order so you do not go round in circles", "Un ordre fixe pour ne pas tourner en rond" }, Project::own, {
        { "freeze", Kind::you, { "Close the writing", "Fermer l'écriture" },
          { "Save a new version whose name says mix. From here on, no new notes. If a part is a problem, it is allowed to disappear, not to be rewritten.",
            "Enregistrez une nouvelle version dont le nom contient mix. À partir d'ici, plus de nouvelles notes. Si une partie pose problème, elle a le droit de disparaître, pas d'être réécrite." },
          "file.saveNewVersion|file.saveAs", "", "tip:Save project|panel:toolbarOverflow" },
        { "balance", Kind::song, { "Faders only, for ten minutes", "Seulement les faders, dix minutes" },
          { "Lower everything and rebuild: kick, bass, voice or melody, then the rest. Use the loudest section. No effect yet. Take a snapshot at the end with [[Mix snapshots (LYNX)]]: it is your point of comparison.",
            "Baissez tout et reconstruisez : grosse caisse, basse, voix ou mélodie, puis le reste. Travaillez sur la section la plus forte. Pas encore d'effets. Prenez un instantané à la fin avec [[Mix snapshots (LYNX)]] : ce sera votre point de comparaison." },
          "panel.mixer", "panel:mixer", "panel:mixer", "", [] (S s, S) { return ! s.mixSnapshots.empty(); }, [] (Song& s, X) { mixsnap::take (s); } },
        { "carve", Kind::song, { "Make room, then add depth", "Faire de la place, puis de la profondeur" },
          { "In this order: cut the useless lows (EQ), calm what jumps out (compressor), then distance (reverb and echo on sends). Each effect must answer a problem you can name aloud.",
            "Dans cet ordre : couper les graves inutiles (EQ), calmer ce qui dépasse (compresseur), puis la distance (réverbe et écho en envoi). Chaque effet doit répondre à un problème que vous savez nommer à voix haute." },
          "", "panel:mixer", "panel:mixer", "", [] (S s, S) {
              return anyEffect (s, [] (const EffectSlot& fx, int) { return isEq (fx.kind); }) && anyEffect (s, [] (const EffectSlot& fx, int) { return isReverb (fx.kind) || isEcho (fx.kind); });
          } },
        { "reference", Kind::app, { "Face the reference", "Affronter la référence" },
          { "Load the record from your brief in [[Reference match...]] and compare at equal loudness. Correct the biggest difference only, then compare again.",
            "Chargez le disque de votre brief dans [[Reference match...]] et comparez à sonie égale. Ne corrigez que la plus grosse différence, puis comparez de nouveau." },
          "", "window:referenceMatch", "window:referenceMatch", "shown:window:referenceMatch" },
        { "ride", Kind::song, { "Bring it to life", "Lui donner vie" },
          { "Automate two or three things, no more: the voice or the melody a little up in the chorus, a reverb that grows at the end of a phrase, the whole a touch lower in the verse.",
            "Automatisez deux ou trois choses, pas plus : la voix ou la mélodie un peu plus haut au refrain, une réverbe qui grandit en fin de phrase, l'ensemble un rien plus bas au couplet." },
          "", "panel:playlist", "panel:playlist", "", [] (S s, S) { return ! s.automations.empty(); } },
        { "elsewhere", Kind::you, { "Listen elsewhere", "Écouter ailleurs" },
          { "Export an MP3 ({{file.exportMp3}}) and listen on a phone, in a car, in the kitchen. Write what bothers you in the notes, without touching anything. Next session, correct that list and only that list.",
            "Exportez un MP3 ({{file.exportMp3}}) et écoutez sur un téléphone, en voiture, dans la cuisine. Écrivez ce qui vous gêne dans les notes, sans rien toucher. À la séance suivante, corrigez cette liste et seulement elle." },
          "file.exportMp3|view.notes", "action:view.notes", "window:notes|id:notesDock" },
    } });

    out.push_back ({ "archive", 2, 15, { "Stage 6: finish and archive", "Étape 6 : finir et archiver" },
                     { "A master, clean files and a project you can reopen", "Un master, des fichiers propres et un projet que l'on peut rouvrir" }, Project::own, {
        { "info", Kind::song, { "Give it a title", "Lui donner un titre" },
          { "Fill the title and the author in [[Project info...]] ({{view.projectInfo}}). A song with a title is much closer to being finished.",
            "Remplissez le titre et l'auteur dans [[Project info...]] ({{view.projectInfo}}). Un morceau qui a un titre est bien plus près d'être fini." },
          "view.projectInfo", "action:view.projectInfo", "window:settings", "", [] (S s, S) { return ! s.info.title.empty() && ! s.info.author.empty(); } },
        { "master", Kind::app, { "Make the master", "Faire le master" },
          { "[[File]] › [[Export]] › [[Master...]] ({{file.exportMaster}}) renders the song and brings it to a loudness target, on your computer. For streaming, about -14 LUFS is a common target; louder is a matter of taste, not of quality.",
            "[[File]] › [[Export]] › [[Master...]] ({{file.exportMaster}}) calcule le morceau et l'amène à une sonie cible, sur votre ordinateur. Pour le streaming, environ -14 LUFS est une cible courante ; plus fort est une affaire de goût, pas de qualité." },
          "file.exportMaster", "action:file.exportMaster", "tip:Export audio|panel:toolbarOverflow", "action:file.exportMaster" },
        { "stems", Kind::you, { "Export the parts", "Exporter les parties" },
          { "In the export window, [[One file per mixer insert (stems)]] makes one file per part: for a remix, a video or a mixing engineer. Those files will open anywhere, even without LYNX.",
            "Dans la fenêtre d'export, [[One file per mixer insert (stems)]] crée un fichier par partie : pour un remix, une vidéo ou un ingénieur du son. Ces fichiers s'ouvriront partout, même sans LYNX." },
          "file.exportWav", "action:file.exportWav", "tip:Export audio|panel:toolbarOverflow" },
        { "collect", Kind::you, { "Gather and tidy", "Rassembler et ranger" },
          { "[[Collect all and save]] puts every file in the project folder. [[Project bones...]] saves your presets and scores apart, ready for another song. Copy the folder to a second disk: a single copy is not an archive.",
            "[[Collect all and save]] met tous les fichiers dans le dossier du projet. [[Project bones...]] enregistre à part vos presets et partitions, prêts pour un autre morceau. Copiez le dossier sur un second disque : une seule copie n'est pas une archive." },
          "", "", "tip:Save project|panel:toolbarOverflow" },
        { "review", Kind::you, { "Two lines for next time", "Deux lignes pour la prochaine fois" },
          { "Write in the notes what worked and what blocked you. Improve your template with it. Then open it and start the next one: the tenth song teaches more than ten months on the first.",
            "Écrivez dans les notes ce qui a marché et ce qui vous a bloqué. Améliorez votre modèle avec cela. Puis ouvrez-le et commencez le suivant : le dixième morceau apprend plus que dix mois passés sur le premier." },
          "view.notes|file.new", "action:view.notes", "window:notes|id:notesDock" },
    } });

    // The final test: an empty project, tasks and no help
    const auto exam = [] (const char* id, Kind kind, Text title, Text text, const char* app, bool (*check) (S, S)) {
        Step s;
        s.id = id;
        s.kind = kind;
        s.title = title;
        s.text = text;
        s.app = app;
        s.check = check;
        s.exam = true;
        return s;
    };
    out.push_back ({ "test", 2, 30, { "Final test", "Test final" },
                     { "Twelve tasks, no ring, no help", "Douze tâches, sans repère ni aide" }, Project::fresh, {
        exam ("beat", Kind::song, { "Write a beat", "Écrire un beat" }, { "A kick on every beat and a clap on 2 and 4.", "Une grosse caisse sur chaque temps et un clap sur 2 et 4." }, "",
              [] (S s, S) { return hasSteps (s, IK::kick, { 0, 4, 8, 12 }) && hasSteps (s, IK::clap, { 4, 12 }); }),
        exam ("tempo", Kind::song, { "Change the tempo", "Changer le tempo" }, { "Set the song to 96 BPM.", "Réglez le morceau sur 96 BPM." }, "", [] (S s, S) { return std::abs (s.bpm - 96.0) < 0.01; }),
        exam ("bass", Kind::song, { "Add a bass", "Ajouter une basse" }, { "A new Tetra channel, at least eight notes, in a second pattern.", "Un nouveau canal Tetra, au moins huit notes, dans un deuxième pattern." }, "",
              [] (S s, S) { return mostNotes (s, IK::tetra) >= 8 && filledPatterns (s).size() >= 2; }),
        exam ("chords", Kind::song, { "Add four chords", "Ajouter quatre accords" }, { "Any instrument, three notes or more each.", "L'instrument de votre choix, trois notes ou plus chacun." }, "", [] (S s, S) { return chordCount (s) >= 4; }),
        exam ("life", Kind::song, { "Make it less mechanical", "Le rendre moins mécanique" }, { "Different velocities, and some swing.", "Des vélocités différentes, et un peu de swing." }, "", [] (S s, S) { return velocitiesVary (s) && s.swing > 0.01f; }),
        exam ("song", Kind::song, { "Arrange 16 bars", "Arranger 16 mesures" }, { "Three patterns or more in the Playlist, over at least 16 bars.", "Trois patterns ou plus dans la Playlist, sur au moins 16 mesures." }, "",
              [] (S s, S) { return songEnd (s) >= 16 * barT && patternsPlaced (s) >= 3; }),
        exam ("parts", Kind::song, { "Mark the parts", "Marquer les parties" }, { "Two sections or two named markers.", "Deux sections ou deux marqueurs nommés." }, "", [] (S s, S) { return song::parts (s) >= 2; }),
        exam ("route", Kind::song, { "Route every channel", "Router chaque canal" }, { "Each channel on an insert of its own.", "Chaque canal sur son propre insert." }, "",
              [] (S s, S) { return channelsPlayed (s) >= 4 && channelsRouted (s); }), // (a new project routes its own four)
        exam ("reverb", Kind::song, { "Share a reverb", "Partager une réverbe" }, { "A reverb on its own insert, with another insert sending to it.", "Une réverbe sur son propre insert, avec un autre insert qui lui envoie du son." }, "",
              [] (S s, S) { return anyEffect (s, [&s] (const EffectSlot& fx, int t) { return isReverb (fx.kind) && receives (s, t); }); }),
        exam ("automation", Kind::song, { "Automate something", "Automatiser quelque chose" }, { "An automation clip in the Playlist, on the control of your choice.", "Un clip d'automation dans la Playlist, sur le réglage de votre choix." }, "",
              [] (S s, S) { return clips (s, ClipKind::automation) > 0; }),
        exam ("listen", Kind::app, { "Listen to it", "L'écouter" }, { "In Song mode, from the start.", "En mode Song, depuis le début." }, "playing", nullptr),
        exam ("save", Kind::app, { "Save it as a new version", "L'enregistrer comme nouvelle version" }, { "With one shortcut.", "Avec un seul raccourci." }, "action:file.saveNewVersion", nullptr),
    } });

    return out;
}
} // namespace lynx::course
