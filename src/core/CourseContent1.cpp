// The LYNX course, part 1: set LYNX up and make a first song with the built-in instruments (core/Course.h).

#include "core/CourseSong.h"

namespace lynx::course
{
using namespace song;

std::vector<Chapter> firstSongChapters()
{
    using S = const Song&;
    using X = const EditContext&;
    std::vector<Chapter> out;

    out.push_back ({ "setup", 0, 12, { "Set up LYNX", "Régler LYNX" },
                     { "Sound, keyboard and folders ready before the first note", "Son, clavier et dossiers prêts avant la première note" }, Project::course, {
        { "language", Kind::app, { "Choose your language and layout", "Choisir sa langue et sa disposition" },
          { "Open [[Settings]] and look at the General page: the [[Language]] box is there, and a change shows after a restart. The layout is in [[View]] › [[Layout]]. This course uses [[Pattern (FL Studio)]]; you will meet the two others later.",
            "Ouvrez [[Settings]] et regardez la page Général : la case [[Language]] s'y trouve, et le changement apparaît après un redémarrage. La disposition se choisit dans [[View]] › [[Layout]]. Ce parcours utilise [[Pattern (FL Studio)]] ; vous découvrirez les deux autres plus loin." },
          "view.settings", "action:view.settings", "window:settings", "shown:window:settings" },
        { "audio", Kind::you, { "Choose the sound output", "Choisir la sortie audio" },
          { "In [[Options]] › [[Audio settings...]], pick a [[Driver]] and an [[Output device]], then click [[Play a test sound]]. With an audio interface, take its ASIO driver. Without one, LYNX ASIO or the shared, low-latency Windows driver is a good start.",
            "Dans [[Options]] › [[Audio settings...]], choisissez un [[Driver]] et un [[Output device]], puis cliquez sur [[Play a test sound]]. Avec une interface audio, prenez son pilote ASIO. Sans interface, LYNX ASIO ou le pilote Windows partagé à faible latence conviennent pour commencer." },
          "", "action:view.settings", "window:settings" },
        { "buffer", Kind::you, { "Find your buffer size", "Trouver sa taille de tampon" },
          { "[[Buffer size]] is a trade: small answers faster when you play, large leaves the processor more room. Start near 256 samples. If the sound crackles, go up one size. If your keyboard feels late, go down one.",
            "[[Buffer size]] est un compromis : petit, il répond plus vite quand vous jouez ; grand, il laisse plus de marge au processeur. Commencez vers 256 échantillons. Si le son craque, montez d'un cran. Si votre clavier semble en retard, descendez d'un cran." },
          "", "action:view.settings", "window:settings" },
        { "keyboard", Kind::app, { "Play notes: MIDI or computer keyboard", "Jouer des notes : clavier MIDI ou du PC" },
          { "Plugged a MIDI keyboard in? Tick it in [[MIDI settings...]] ({{view.midiSettings}}). No keyboard? {{view.typingPiano}} turns the computer keys into a piano: two rows of letters are two octaves. While it is on, plain letters play notes instead of being shortcuts. Turn it on, play, turn it off.",
            "Un clavier MIDI est branché ? Cochez-le dans [[MIDI settings...]] ({{view.midiSettings}}). Pas de clavier ? {{view.typingPiano}} transforme les touches du PC en piano : deux rangées de lettres font deux octaves. Tant qu'il est actif, les lettres seules jouent des notes au lieu d'être des raccourcis. Activez-le, jouez, désactivez-le." },
          "view.midiSettings|view.typingPiano", "action:view.midiSettings", "tip:Typing keyboard to piano|window:settings", "action:view.typingPiano|action:view.midiSettings" },
        { "plugins", Kind::app, { "Show LYNX your plugins", "Montrer ses plugins à LYNX" },
          { "The [[Plugin manager]] lists the VST3 and CLAP folders and scans them. Everything in this course is made with built-in tools, so an empty list is fine.",
            "Le [[Plugin manager]] liste les dossiers VST3 et CLAP et les analyse. Tout ce parcours se fait avec les outils intégrés : une liste vide ne pose aucun problème." },
          "", "window:plugin-manager", "window:plugin-manager", "shown:window:plugin-manager" },
        { "extras", Kind::you, { "Meet the LYNX extras", "Découvrir les Extras LYNX" },
          { "[[Options]] › [[LYNX extras...]] gathers the functions LYNX adds, one switch each. Two presets sum it up: [[Recommended]], and [[FL-exact (turn all LYNX extras off)]] if you want what you know from FL Studio. Nothing is final here: come back whenever a command is missing.",
            "[[Options]] › [[LYNX extras...]] réunit les fonctions ajoutées par LYNX, avec un interrupteur chacune. Deux préréglages résument tout : [[Recommended]], et [[FL-exact (turn all LYNX extras off)]] pour retrouver ce que l'on connaît de FL Studio. Rien n'est définitif : revenez ici si une commande vous manque." },
          "", "action:view.settings", "window:settings" },
        { "save", Kind::app, { "Save the project", "Enregistrer le projet" },
          { "Press {{file.save}} and give the song its own folder: recordings and exports will then stay with it. LYNX also keeps automatic backups; [[File]] › [[Versions...]] lists them.",
            "Appuyez sur {{file.save}} et donnez au morceau son propre dossier : les enregistrements et les exports resteront avec lui. LYNX garde aussi des sauvegardes automatiques ; [[File]] › [[Versions...]] les liste." },
          "file.save", "action:file.save", "tip:Save project|panel:toolbarOverflow", "action:file.save|action:file.saveAs|action:file.saveNewVersion" },
    } });

    out.push_back ({ "find", 0, 10, { "Find your way", "Se repérer" },
                     { "The five windows, the transport and the safety nets", "Les cinq fenêtres, le transport et les filets de sécurité" }, Project::course, {
        { "rack", Kind::app, { "Channel rack: the instruments", "Channel Rack : les instruments" },
          { "{{panel.channelRack}} shows or hides the Channel rack. One row per instrument, with 16 squares to program a rhythm. Press it twice to see it go and come back.",
            "{{panel.channelRack}} affiche ou masque le Channel Rack. Une ligne par instrument, avec 16 cases pour programmer un rythme. Appuyez deux fois pour le voir partir et revenir." },
          "panel.channelRack", "panel:channelRack", "panel:channelRack", "action:panel.channelRack" },
        { "piano", Kind::app, { "Piano roll: the notes", "Piano Roll : les notes" },
          { "{{panel.pianoRoll}} opens the Piano roll, where you draw the notes of the selected instrument. Up is higher, right is later.",
            "{{panel.pianoRoll}} ouvre le Piano Roll, où l'on dessine les notes de l'instrument choisi. Plus haut, c'est plus aigu ; plus à droite, c'est plus tard." },
          "panel.pianoRoll", "panel:pianoRoll", "panel:pianoRoll", "action:panel.pianoRoll" },
        { "playlist", Kind::app, { "Playlist: the song", "Playlist : le morceau" },
          { "{{panel.playlist}} opens the Playlist: the timeline where patterns, audio and automation become a song.",
            "{{panel.playlist}} ouvre la Playlist : la ligne du temps où patterns, audio et automations deviennent un morceau." },
          "panel.playlist", "panel:playlist", "panel:playlist", "action:panel.playlist" },
        { "mixer", Kind::app, { "Mixer: the balance", "Mixer : l'équilibre" },
          { "{{panel.mixer}} opens the Mixer. Each strip is an insert with effect slots and a fader, and everything ends in the Master on the left.",
            "{{panel.mixer}} ouvre le Mixer. Chaque tranche est un insert avec des emplacements d'effets et un fader ; tout finit dans le Master, à gauche." },
          "panel.mixer", "panel:mixer", "panel:mixer", "action:panel.mixer" },
        { "browser", Kind::app, { "Browser and Plugin picker: the raw material", "Browser et sélecteur de plugins : la matière" },
          { "{{panel.browser}} shows the Browser (samples, presets, projects) and {{browser.search}} searches it. {{view.pluginPicker}} opens the Plugin picker, with every instrument and effect by category.",
            "{{panel.browser}} affiche le Browser (samples, presets, projets) et {{browser.search}} y cherche. {{view.pluginPicker}} ouvre le sélecteur de plugins, avec tous les instruments et effets par catégorie." },
          "panel.browser|view.pluginPicker|browser.search", "panel:browser", "panel:browser", "action:panel.browser|action:view.pluginPicker" },
        { "transport", Kind::app, { "Play, stop, and the two modes", "Lire, arrêter, et les deux modes" },
          { "{{transport.playStop}} plays and stops. {{transport.toggleMode}} switches between Pattern mode, which loops the pattern you are editing, and Song mode, which plays the Playlist. If you hear nothing, check this mode first. Go back to Pattern mode before the next chapter.",
            "{{transport.playStop}} lance et arrête la lecture. {{transport.toggleMode}} passe du mode Pattern, qui boucle le pattern en cours, au mode Song, qui joue la Playlist. Si vous n'entendez rien, vérifiez d'abord ce mode. Revenez en mode Pattern avant le chapitre suivant." },
          "transport.playStop|transport.toggleMode", "action:transport.toggleMode", "tip:Song mode|id:toolbar.songMode|panel:toolbarOverflow", "action:transport.toggleMode" },
        { "palette", Kind::app, { "Find any command by its name", "Trouver une commande par son nom" },
          { "{{view.commandPalette}} opens the command palette. Type a few letters of what you want, in your own language: menus, settings and tools are all in it, each with its key.",
            "{{view.commandPalette}} ouvre la palette de commandes. Tapez quelques lettres de ce que vous cherchez, dans votre langue : menus, réglages et outils y sont tous, avec leur touche." },
          "view.commandPalette", "action:view.commandPalette", "id:palette", "action:view.commandPalette" },
        { "undo", Kind::app, { "Undo without fear", "Annuler sans crainte" },
          { "{{edit.undo}} takes back one step at a time, {{edit.redo}} brings it back. The [[Undo history]] ({{edit.history}}) lists every step: click one to return there.",
            "{{edit.undo}} revient en arrière étape par étape, {{edit.redo}} rétablit. L'[[Undo history]] ({{edit.history}}) liste toutes les étapes : cliquez sur l'une d'elles pour y revenir." },
          "edit.undo|edit.redo|edit.history", "action:edit.history", "window:history", "shown:window:history" },
        { "shortcuts", Kind::app, { "Your shortcuts, on one sheet", "Vos raccourcis sur une seule fiche" },
          { "{{help.shortcuts}} shows every key. Any of them can be changed in [[Options]] › [[Manage shortcuts...]]; this course then shows your keys, not the default ones.",
            "{{help.shortcuts}} affiche toutes les touches. Chacune se change dans [[Options]] › [[Manage shortcuts...]] ; ce parcours affiche alors vos touches, pas celles d'origine." },
          "help.shortcuts", "action:help.shortcuts", "panel:shortcuts", "action:help.shortcuts" },
    } });

    out.push_back ({ "beat", 0, 14, { "The beat", "Le beat" },
                     { "Channel rack: from the first square to a groove", "Channel Rack : de la première case au groove" }, Project::course, {
        { "kick", Kind::song, { "Lay down the kick", "Poser la grosse caisse" },
          { "On the Kick row, click squares 1, 5, 9 and 13. One square is a sixteenth note and four squares make a beat, so the kick marks every beat. A right-click erases a square.",
            "Sur la ligne Kick, cliquez sur les cases 1, 5, 9 et 13. Une case vaut une double croche et quatre cases font un temps : la grosse caisse marque chaque temps. Un clic droit efface une case." },
          "", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return hasSteps (s, IK::kick, { 0, 4, 8, 12 }); }, [] (Song& s, X x) { drum (s, x, IK::kick, "Kick", { 0, 4, 8, 12 }); } },
        { "clap", Kind::song, { "Answer with the clap", "Répondre avec le clap" },
          { "On the Clap row, click squares 5 and 13: beats 2 and 4. This backbeat is what makes heads nod.",
            "Sur la ligne Clap, cliquez sur les cases 5 et 13 : les temps 2 et 4. C'est ce contretemps qui fait hocher la tête." },
          "", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return hasSteps (s, IK::clap, { 4, 12 }); }, [] (Song& s, X x) { drum (s, x, IK::clap, "Clap", { 4, 12 }); } },
        { "hat", Kind::song, { "Fill the hat in one go", "Remplir le charleston d'un coup" },
          { "Right-click the name Hat and choose [[Fill each 2 steps]]. The channel menu saves many clicks: look at what else is in it, you will use it all along.",
            "Faites un clic droit sur le nom Hat et choisissez [[Fill each 2 steps]]. Le menu d'un canal évite bien des clics : regardez ce qu'il contient, vous vous en servirez tout du long." },
          "", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return hasSteps (s, IK::hat, { 0, 2, 4, 6, 8, 10, 12, 14 }); },
          [] (Song& s, X x) { drum (s, x, IK::hat, "Hat", { 0, 2, 4, 6, 8, 10, 12, 14 }); } },
        { "tempo", Kind::song, { "Listen, and set the tempo to 118", "Écouter et régler le tempo sur 118" },
          { "Press {{transport.playStop}}. While it plays, drag the tempo in the toolbar, or double-click it and type 118. To find the tempo of a song you hear, tap it with the tempo tapper ({{view.tempoTapper}}).",
            "Appuyez sur {{transport.playStop}}. Pendant la lecture, faites glisser le tempo dans la barre d'outils, ou double-cliquez dessus et tapez 118. Pour trouver le tempo d'un morceau que vous entendez, battez-le avec le tapeur de tempo ({{view.tempoTapper}})." },
          "transport.playStop|view.tempoTapper", "", "tip:Tempo (BPM)|id:toolbar.tempo|panel:toolbarOverflow", "", [] (S s, S) { return std::abs (s.bpm - 118.0) < 0.01; },
          [] (Song& s, X) { s.bpm = 118.0; } },
        { "velocity", Kind::song, { "Make the hat breathe", "Faire respirer le charleston" },
          { "Select the Hat, press {{rack.graphEditor}} and draw the bars at different heights: that is velocity, how hard each hit is played. Accent one hit out of two. Equal hits sound like a machine.",
            "Sélectionnez Hat, appuyez sur {{rack.graphEditor}} et dessinez les barres à des hauteurs différentes : c'est la vélocité, la force de chaque coup. Accentuez un coup sur deux. Des coups tous égaux sonnent comme une machine." },
          "rack.graphEditor", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return velocitiesVary (s); },
          [] (Song& s, X x) {
              drum (s, x, IK::hat, "Hat", { 0, 2, 4, 6, 8, 10, 12, 14 });
              for (auto& n : s.patterns[(std::size_t) s.currentPattern].notes.edit())
                  if (n.channel == find (s, IK::hat))
                      n.velocity = (n.start / stepT) % 4 == 2 ? 0.86f : 0.5f;
          } },
        { "swing", Kind::song, { "Add a little swing", "Ajouter un peu de swing" },
          { "Turn the [[Swing]] control of the toolbar to about 20 %. Every second sixteenth comes a little late and the beat stops being square. Then try the lights of the rack: a click mutes a channel, a right-click plays it alone.",
            "Tournez le réglage [[Swing]] de la barre d'outils jusqu'à 20 % environ. Une double croche sur deux arrive un peu en retard et le beat perd sa raideur. Essayez ensuite les voyants du rack : un clic coupe un canal, un clic droit le joue seul." },
          "", "", "tip:Swing|panel:toolbarOverflow", "", [] (S s, S) { return s.swing > 0.01f; }, [] (Song& s, X) { s.swing = 0.2f; } },
        { "name", Kind::song, { "Name and color the pattern", "Nommer et colorer le pattern" },
          { "With the Channel rack in front, choose [[Rename and color...]] in the pattern box of the toolbar, and call the pattern Beat. In a song of thirty patterns, names and colors are what lets you find your way.",
            "Dans la case du pattern de la barre d'outils, choisissez [[Rename and color...]] et appelez le pattern Beat. Dans un morceau de trente patterns, ce sont les noms et les couleurs qui permettent de s'y retrouver." },
          "pattern.rename", "", "tip:Pattern|panel:toolbarOverflow", "", [] (S s, S) {
              return std::any_of (s.patterns.begin(), s.patterns.end(), [] (const Pattern& p) { return ! p.notes.empty() && ownName (p.name, "Pattern"); });
          },
          [] (Song& s, X x) {
              auto& p = s.patterns[(std::size_t) beatPattern (s, x)];
              p.name = "Beat";
              p.colour = 0xffe5383b;
          } },
        { "clone", Kind::song, { "Clone it to make a variation", "Le cloner pour créer une variation" },
          { "{{pattern.clone}} copies the pattern with its notes. In the copy, add two or three Snare hits at the end of the bar: you have a fill. {{pattern.previous}} and {{pattern.next}} go from one pattern to the other.",
            "{{pattern.clone}} copie le pattern avec ses notes. Dans la copie, ajoutez deux ou trois coups de Snare en fin de mesure : voilà une relance. {{pattern.previous}} et {{pattern.next}} passent d'un pattern à l'autre." },
          "pattern.clone|pattern.next|pattern.previous", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return mostNotes (s, IK::snare) >= 2 && filledPatterns (s).size() >= 2; },
          [] (Song& s, X x) {
              const auto beat = beatPattern (s, x);
              auto copy = s.patterns[(std::size_t) beat];
              copy.name = x.french ? "Beat relance" : "Beat fill";
              copy.uid = 0;
              const auto snare = channel (s, IK::snare, "Snare", 0, 0.8f);
              for (const auto step : { 11, 14, 15 })
                  copy.notes.push_back (note (snare, step * stepT, stepT, 60, 0.6f + 0.02f * (float) step));
              copy.sortNotes();
              s.patterns.push_back (std::move (copy));
              s.currentPattern = (int) s.patterns.size() - 1;
          } },
    } });

    out.push_back ({ "bass", 0, 15, { "The bass", "La basse" },
                     { "Piano roll: draw, copy, tighten", "Piano Roll : dessiner, copier, caler" }, Project::course, {
        { "tetra", Kind::song, { "New pattern, new instrument", "Nouveau pattern, nouvel instrument" },
          { "Press {{pattern.nextEmpty}} for an empty pattern and call it Bass. Then click the + box under the last channel of the rack and pick Tetra, LYNX's FM synth. One idea per pattern: you will assemble them in the Playlist.",
            "Appuyez sur {{pattern.nextEmpty}} pour obtenir un pattern vide et appelez-le Bass. Cliquez ensuite sur la case + sous le dernier canal du rack et choisissez Tetra, le synthé FM de LYNX. Une idée par pattern : vous les assemblerez dans la Playlist." },
          "pattern.nextEmpty", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return find (s, IK::tetra) >= 0; }, [] (Song& s, X) { s.currentPattern = pattern (s, "Bass", 0xff3f88c5); bass (s); } },
        { "key", Kind::song, { "Choose the key: A minor", "Choisir la tonalité : la mineur" },
          { "In the Piano roll menu, [[Scale highlighting]], choose A as [[Root note]] and [[Minor Natural (Aeolian)]]. The notes of the scale stand out: stay on them and nothing will sound wrong.",
            "Dans le menu du Piano Roll, [[Scale highlighting]], choisissez A (la) comme [[Root note]] et [[Minor Natural (Aeolian)]]. Les notes de la gamme ressortent : restez dessus et rien ne sonnera faux." },
          "", "panel:pianoRoll", "panel:pianoRoll", "", [] (S s, S) { const auto k = projectkey::get (s); return k && k->root == 9; }, [] (Song& s, X) { projectkey::set (s, tour::defaultKey()); } },
        { "draw", Kind::song, { "Draw one bar of bass", "Dessiner une mesure de basse" },
          { "Open the Piano roll of Tetra ({{panel.pianoRoll}}), take the pencil ({{pianoRoll.tool.pencil}}) and place five short A notes, low on the keyboard, on steps 1, 4, 7, 11 and 15. Drag the end of a note to change its length, right-click to erase it.",
            "Ouvrez le Piano Roll de Tetra ({{panel.pianoRoll}}), prenez le crayon ({{pianoRoll.tool.pencil}}) et posez cinq la courts, dans le grave, sur les cases 1, 4, 7, 11 et 15. Tirez la fin d'une note pour changer sa durée, clic droit pour l'effacer." },
          "panel.pianoRoll|pianoRoll.tool.pencil|pianoRoll.tool.eraser", "panel:pianoRoll", "panel:pianoRoll", "", [] (S s, S) { return mostNotes (s, IK::tetra) >= 5; }, [] (Song& s, X) { writeBass (s, 1); } },
        { "copy", Kind::song, { "Copy it over four bars, and move it", "Le copier sur quatre mesures et le déplacer" },
          { "Select everything ({{pianoRoll.selectAll}}) and duplicate three times ({{pianoRoll.duplicate}}). Then select each copy with the lasso ({{pianoRoll.tool.lasso}}) and move it with {{pianoRoll.transposeUp}} and {{pianoRoll.transposeDown}}: A, F, C, G. {{pianoRoll.octaveUp}} moves by an octave.",
            "Sélectionnez tout ({{pianoRoll.selectAll}}) et dupliquez trois fois ({{pianoRoll.duplicate}}). Prenez ensuite chaque copie au lasso ({{pianoRoll.tool.lasso}}) et déplacez-la avec {{pianoRoll.transposeUp}} et {{pianoRoll.transposeDown}} : la, fa, do, sol. {{pianoRoll.octaveUp}} déplace d'une octave." },
          "pianoRoll.selectAll|pianoRoll.duplicate|pianoRoll.tool.lasso|pianoRoll.transposeUp|pianoRoll.transposeDown|pianoRoll.octaveUp", "panel:pianoRoll", "panel:pianoRoll", "", [] (S s, S) {
              const auto p = patternOf (s, IK::tetra);
              if (p < 0)
                  return false;
              std::set<int> keys;
              for (const auto& n : s.patterns[(std::size_t) p].notes)
                  if (n.channel == find (s, IK::tetra))
                      keys.insert (n.key);
              return keys.size() >= 3 && mostNotes (s, IK::tetra) >= 12;
          },
          [] (Song& s, X) { writeBass (s, 4); } },
        { "cut", Kind::you, { "Cut and join", "Couper et recoller" },
          { "The knife ({{pianoRoll.tool.knife}}) cuts the notes it crosses. {{pianoRoll.glue}} joins touching notes. Try both on one long note, then undo.",
            "Le couteau ({{pianoRoll.tool.knife}}) coupe les notes qu'il traverse. {{pianoRoll.glue}} recolle les notes qui se touchent. Essayez les deux sur une note longue, puis annulez." },
          "pianoRoll.tool.knife|pianoRoll.glue", "panel:pianoRoll", "panel:pianoRoll" },
        { "quantize", Kind::you, { "Snap to the grid, or leave it", "Se caler sur la grille, ou en sortir" },
          { "{{pianoRoll.quickQuantize}} puts notes back on the grid, {{pianoRoll.quantizeStarts}} only their starts. To place a note between two lines, hold Alt while you drag it: snap is off as long as you hold it.",
            "{{pianoRoll.quickQuantize}} remet les notes sur la grille, {{pianoRoll.quantizeStarts}} seulement leur début. Pour poser une note entre deux lignes, gardez Alt enfoncé en la déplaçant : le magnétisme est coupé tant que vous tenez la touche." },
          "pianoRoll.quickQuantize|pianoRoll.quantizeStarts", "panel:pianoRoll", "panel:pianoRoll" },
        { "slide", Kind::song, { "Write a slide", "Écrire une note glissée" },
          { "Press {{pianoRoll.slide}} and draw a short note over the end of a bass note, a few keys higher: the note that is sounding glides to it. Press {{pianoRoll.slide}} again to go back to normal notes.",
            "Appuyez sur {{pianoRoll.slide}} et dessinez une note courte sur la fin d'une note de basse, quelques touches plus haut : la note en cours glisse jusqu'à elle. Appuyez de nouveau sur {{pianoRoll.slide}} pour revenir aux notes normales." },
          "pianoRoll.slide", "panel:pianoRoll", "panel:pianoRoll", "", [] (S s, S) { return anyNote (s, [] (const Note& n) { return n.slide; }); },
          [] (Song& s, X) {
              if (mostNotes (s, IK::tetra) < 1)
                  writeBass (s, 4);
              const auto p = patternOf (s, IK::tetra);
              auto n = note (find (s, IK::tetra), 3 * barT + 15 * stepT, stepT, 33);
              n.slide = true;
              s.patterns[(std::size_t) p].notes.push_back (n);
              s.patterns[(std::size_t) p].sortNotes();
          } },
    } });

    out.push_back ({ "chords", 0, 18, { "Chords and melody", "Accords et mélodie" },
                     { "Write, play, record, enrich", "Écrire, jouer, enregistrer, enrichir" }, Project::course, {
        { "stamp", Kind::song, { "Stamp four chords", "Tamponner quatre accords" },
          { "New pattern, new channel: Helix, LYNX's wavetable synth. In the Piano roll menu, [[Chord stamp]] writes a whole chord per click, with the clicked note as its root. Stamp Am, F, C and G, one bar each. {{pianoRoll.stampNone}} goes back to single notes.",
            "Nouveau pattern, nouveau canal : Helix, le synthé à tables d'ondes de LYNX. Dans le menu du Piano Roll, [[Chord stamp]] écrit un accord entier par clic, la note cliquée étant sa fondamentale. Tamponnez Am, F, C et G, une mesure chacun. {{pianoRoll.stampNone}} revient aux notes seules." },
          "pattern.nextEmpty|pianoRoll.stampNone", "panel:pianoRoll", "in:pianoRoll/tip:Chord stamp|panel:pianoRoll", "", [] (S s, S) { return find (s, IK::helix) >= 0 && chordCount (s, IK::helix) >= 4; },
          [] (Song& s, X x) { writeChords (s, x); } },
        { "helper", Kind::app, { "Ask for the next chord", "Demander l'accord suivant" },
          { "Select a chord, then open [[Chord helper]] from the [[Tools]] menu. It suggests what can follow, from close keys and borrowed chords. Listen to a few suggestions, even if you keep yours.",
            "Sélectionnez un accord, puis ouvrez [[Chord helper]] dans le menu [[Tools]]. Il propose des suites possibles, dans les tonalités proches et les accords empruntés. Écoutez quelques propositions, même si vous gardez les vôtres." },
          "", "action:pianoRoll.chordHelper", "window:chordHelper", "shown:window:chordHelper" },
        { "strum", Kind::song, { "Strum the chords", "Égrener les accords" },
          { "Select the chords and press {{pianoRoll.strum}}. Start the notes a few milliseconds apart, as a hand on strings would. A little is enough.",
            "Sélectionnez les accords et appuyez sur {{pianoRoll.strum}}. Décalez les notes de quelques millisecondes, comme une main sur des cordes. Un tout petit écart suffit." },
          "pianoRoll.strum", "panel:pianoRoll", "panel:pianoRoll", "", [] (S s, S) { return strummed (s); }, [] (Song& s, X x) { writeChords (s, x, 24); } },
        { "ghost", Kind::app, { "See the other parts behind yours", "Voir les autres parties derrière la sienne" },
          { "{{pianoRoll.ghostNotes}} shows the notes of the other channels as ghosts. Write your melody on the notes of the chords and it will always fit.",
            "{{pianoRoll.ghostNotes}} montre les notes des autres canaux en fantômes. Écrivez votre mélodie sur les notes des accords : elle tombera toujours juste." },
          "pianoRoll.ghostNotes", "panel:pianoRoll", "panel:pianoRoll", "action:pianoRoll.ghostNotes" },
        { "record", Kind::song, { "Record a melody", "Enregistrer une mélodie" },
          { "New pattern, select the Synth. Turn on the metronome ({{transport.metronome}}) and the count-in ({{record.countIn}}), press {{transport.record}}, choose [[Notes and automation]], and play. No keyboard? Draw it: eight notes are enough.",
            "Nouveau pattern, sélectionnez Synth. Activez le métronome ({{transport.metronome}}) et le décompte ({{record.countIn}}), appuyez sur {{transport.record}}, choisissez [[Notes and automation]], et jouez. Pas de clavier ? Dessinez-la : huit notes suffisent." },
          "transport.metronome|record.countIn|transport.record", "panel:pianoRoll", "tip:Record|id:toolbar.record|panel:toolbarOverflow", "", [] (S s, S) { return mostNotes (s, IK::synth) >= 8; },
          [] (Song& s, X x) { writeMelody (s, x); } },
        { "clean", Kind::you, { "Clean the take up", "Nettoyer la prise" },
          { "A take is rarely on time. {{pianoRoll.quantizeStarts}} aligns the starts and keeps the lengths you played, {{pianoRoll.legato}} stretches each note to the next. Keep a take you like as it is: exact is not always better.",
            "Une prise tombe rarement en place. {{pianoRoll.quantizeStarts}} aligne les débuts et garde les durées jouées, {{pianoRoll.legato}} allonge chaque note jusqu'à la suivante. Une prise qui vous plaît peut rester telle quelle : exact ne veut pas dire meilleur." },
          "pianoRoll.quantizeStarts|pianoRoll.legato", "panel:pianoRoll", "panel:pianoRoll" },
        { "arp", Kind::song, { "Turn chords into an arpeggio", "Transformer les accords en arpège" },
          { "Two ways. {{pianoRoll.arpeggiate}} writes the arpeggio as notes you can edit. The channel's own [[Arpeggiator]], in its right-click menu, plays it live and leaves the chords untouched. Try one on a copy of the chord pattern.",
            "Deux façons. {{pianoRoll.arpeggiate}} écrit l'arpège en notes modifiables. L'[[Arpeggiator]] du canal, dans son menu du clic droit, le joue en direct sans toucher aux accords. Essayez-en un sur une copie du pattern d'accords." },
          "pianoRoll.arpeggiate|pattern.clone", "panel:pianoRoll", "panel:pianoRoll", "", [] (S s, S before) {
              return noteCount (s) >= noteCount (before) + 4 || std::any_of (s.channels.begin(), s.channels.end(), [] (const ChannelDef& c) { return c.arp.enabled(); });
          },
          [] (Song& s, X x) {
              const auto c = lead (s);
              const auto p = pattern (s, x.french ? "Arpège" : "Arpeggio", 0xff44a06a);
              std::vector<Note> notes;
              for (int b = 0; b < 4; ++b)
                  for (int i = 0; i < 8; ++i)
                      notes.push_back (note (c, b * barT + i * 2 * stepT, 2 * stepT, chordKeys[b][i % 3] + 12, 0.6f));
              write (s, p, c, notes);
          } },
    } });

    out.push_back ({ "sounds", 0, 16, { "Shape the sounds", "Façonner les sons" },
                     { "LYNX instruments, presets, envelopes and movement", "Instruments LYNX, presets, enveloppes et mouvement" }, Project::course, {
        { "preset", Kind::song, { "Browse the presets", "Parcourir les presets" },
          { "Click the name of the Synth channel to open its settings and go through its presets while the pattern plays. Choose with your ears, not by the name.",
            "Cliquez sur le nom du canal Synth pour ouvrir ses réglages et parcourez ses presets pendant que le pattern joue. Choisissez à l'oreille, pas au nom." },
          "", "panel:channelRack", "panel:channelRack", "", [] (S s, S before) { return soundChanged (s, before); },
          [] (Song& s, X) {
              auto& c = s.channels[(std::size_t) lead (s)];
              for (const auto& [name, settings] : synthPresets())
                  if (name == "Pluck" && ! (settings == c.synth))
                  {
                      c.synth = settings;
                      return;
                  }
              c.synth = synthPresets().back().second;
          } },
        { "filter", Kind::song, { "Filter and envelope on Helix", "Filtre et enveloppe sur Helix" },
          { "Open Helix, switch filter 1 on and lower its frequency until the chords go round and dark. Then raise the attack of the amp envelope: the chords swell in instead of hitting. Filter and envelope do most of the work in a sound.",
            "Ouvrez Helix, activez le filtre 1 et baissez sa fréquence jusqu'à des accords ronds et sombres. Montez ensuite l'attaque de l'enveloppe d'amplitude : les accords gonflent au lieu de frapper. Filtre et enveloppe font l'essentiel d'un son." },
          "", "panel:channelRack", "panel:channelRack", "", [] (S s, S before) { return soundChanged (s, before); },
          [] (Song& s, X x) {
              auto& c = s.channels[(std::size_t) chords (s, x)];
              const auto& d = wt::defaults();
              for (auto i = c.modelParams.size(); i < d.size(); ++i)
                  c.modelParams.push_back ((float) d[i]);
              c.modelParams[(std::size_t) (wt::filterBase (0) + wt::flt::on)] = 1.0f;
              auto& f = c.modelParams[(std::size_t) (wt::filterBase (0) + wt::flt::freq)];
              f = f < 0.56f ? 0.6f : 0.55f; // (0..1 = 20 Hz .. 20 kHz: about 1 kHz)
          } },
        { "bells", Kind::song, { "Add bells", "Ajouter des cloches" },
          { "New pattern, new channel: LYNX Model, which computes struck objects such as marimba, bells or kalimba. Write a dozen high notes from the chords, off the strong beats.",
            "Nouveau pattern, nouveau canal : LYNX Model, qui calcule des objets frappés comme un marimba, des cloches ou une kalimba. Écrivez une douzaine de notes aiguës tirées des accords, en dehors des temps forts." },
          "pattern.nextEmpty", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return mostNotes (s, IK::lynxModel) >= 4; }, [] (Song& s, X x) { writeBells (s, x); } },
        { "lfo", Kind::song, { "Make a knob move by itself", "Faire bouger un bouton tout seul" },
          { "Right-click the pan knob of the bells and choose [[Modulate with]], then a new LFO. The knob now follows a slow wave. It works on nearly every knob in LYNX, and [[Tools]] › [[Modulators...]] lists them all.",
            "Faites un clic droit sur le bouton de panoramique des cloches et choisissez [[Modulate with]], puis un nouveau LFO. Le bouton suit maintenant une onde lente. Cela marche sur presque tous les boutons de LYNX, et [[Tools]] › [[Modulators...]] les liste tous." },
          "", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return std::any_of (s.modulators.begin(), s.modulators.end(), [] (const Modulator& m) { return ! m.routes.empty(); }); },
          [] (Song& s, X x) {
              auto m = Modulator::make (ModKind::lfo);
              m.name = "LFO 1";
              m.beats = 8.0;
              m.routes.push_back ({ { AutomationTargetKind::channelPan, bells (s, x), 0, 0 }, 0.3f });
              s.modulators.push_back (std::move (m));
          } },
        { "clone", Kind::song, { "Thicken with a clone", "Épaissir avec un clone" },
          { "Select the bells and press {{rack.clone}}. Give the copy another preset, less volume and the opposite pan, and copy the notes to it. Two different sounds on the same notes sound wider than one loud one.",
            "Sélectionnez les cloches et appuyez sur {{rack.clone}}. Donnez à la copie un autre preset, moins de volume et le panoramique opposé, et copiez-y les notes. Deux sons différents sur les mêmes notes sonnent plus large qu'un seul son fort." },
          "rack.clone", "panel:channelRack", "panel:channelRack", "", [] (S s, S before) { return s.channels.size() > before.channels.size(); },
          [] (Song& s, X x) {
              const auto from = bells (s, x);
              auto copy = s.channels[(std::size_t) from];
              copy.name += " 2";
              copy.uid = 0;
              copy.volume *= 0.7f;
              copy.pan = -0.35f;
              copy.mixerTrack = 0;
              s.channels[(std::size_t) from].pan = 0.35f;
              s.channels.push_back (std::move (copy));
              const auto to = (int) s.channels.size() - 1;
              if (const auto p = patternOf (s, IK::lynxModel); p >= 0)
              {
                  auto& list = s.patterns[(std::size_t) p].notes.edit();
                  const auto count = list.size();
                  for (std::size_t i = 0; i < count; ++i)
                      if (list[i].channel == from)
                      {
                          auto n = list[i];
                          n.channel = to;
                          list.push_back (n);
                      }
                  s.patterns[(std::size_t) p].sortNotes();
              }
          } },
        { "freeze", Kind::song, { "Freeze a heavy channel", "Figer un canal gourmand" },
          { "Right-click a channel and choose [[Freeze]]: LYNX plays a recording of it and the instrument stops using the processor. Its notes are locked until you choose [[Unfreeze]]. The project goes on sounding the same.",
            "Faites un clic droit sur un canal et choisissez [[Freeze]] : LYNX joue son enregistrement et l'instrument ne consomme plus de processeur. Ses notes sont verrouillées jusqu'à [[Unfreeze]]. Le projet sonne toujours pareil." },
          "", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return std::any_of (s.channels.begin(), s.channels.end(), [] (const ChannelDef& c) { return c.freeze.on(); }); } },
    } });

    out.push_back ({ "samples", 0, 16, { "Samples and audio", "Samples et audio" },
                     { "Make your own samples, with nothing to download", "Fabriquer ses propres samples, sans rien télécharger" }, Project::course, {
        { "render", Kind::song, { "Turn a pattern into audio", "Transformer un pattern en audio" },
          { "Open the menu of the pattern box in the toolbar and choose [[Render as audio clip...]] for the chords. You get an audio clip to place in the Playlist. A sound you froze as audio can be cut, reversed and stretched.",
            "Ouvrez le menu de la case du pattern dans la barre d'outils et choisissez [[Render as audio clip...]] pour les accords. Vous obtenez un clip audio à poser dans la Playlist. Un son passé en audio se coupe, s'inverse et s'étire." },
          "", "panel:playlist", "tip:Pattern|panel:toolbarOverflow", "", [] (S s, S) { return clips (s, ClipKind::audio) > 0; }, [] (Song& s, X x) { addSample (s, x, 3); } },
        { "reverse", Kind::song, { "Reverse it to make a riser", "L'inverser pour créer une montée" },
          { "Select the clip and press {{playlist.reverseClips}}. Backwards, the chord grows until it stops dead: place it just before a chorus and the ear waits for what comes next.",
            "Sélectionnez le clip et appuyez sur {{playlist.reverseClips}}. À l'envers, l'accord grandit puis s'arrête net : placé juste avant un refrain, il fait attendre la suite." },
          "playlist.reverseClips", "panel:playlist", "panel:playlist", "", [] (S s, S) {
              return anyClip (s, [] (const Clip& c) { return c.kind == ClipKind::audio && c.reversed; });
          },
          [] (Song& s, X x) {
              auto i = firstAudioClip (s);
              if (i < 0)
                  i = addSample (s, x, 3);
              s.playlist[(std::size_t) i].reversed = true;
          } },
        { "fade", Kind::song, { "Fades and clip gain", "Fondus et gain du clip" },
          { "Drag the top corners of the clip to fade it in or out, and its gain handle to set its level. A short fade at both ends also removes clicks.",
            "Tirez les coins du haut du clip pour un fondu d'entrée ou de sortie, et sa poignée de gain pour régler son niveau. Un petit fondu à chaque bout supprime aussi les clics." },
          "", "panel:playlist", "panel:playlist", "", [] (S s, S) { return anyClip (s, [] (const Clip& c) { return c.kind == ClipKind::audio && (c.fadeIn > 0 || c.fadeOut > 0); }); },
          [] (Song& s, X x) {
              auto i = firstAudioClip (s);
              if (i < 0)
                  i = addSample (s, x, 3);
              s.playlist[(std::size_t) i].fadeIn = barT / 2;
              s.playlist[(std::size_t) i].fadeOut = stepT / 4;
          } },
        { "pitch", Kind::song, { "Pitch and stretch", "Hauteur et étirement" },
          { "{{playlist.pitchClipsDown}} and {{playlist.pitchClipsUp}} move the selected clip by a semitone. To change its length, turn Stretch on in the Playlist and drag its edge: [[Fit to tempo]] in the clip menu does it for you.",
            "{{playlist.pitchClipsDown}} et {{playlist.pitchClipsUp}} décalent le clip choisi d'un demi-ton. Pour changer sa durée, activez l'étirement dans la Playlist et tirez son bord ; [[Fit to tempo]], dans le menu du clip, le fait pour vous." },
          "playlist.pitchClipsDown|playlist.pitchClipsUp", "panel:playlist", "panel:playlist", "", [] (S s, S) {
              return anyClip (s, [] (const Clip& c) { return c.kind == ClipKind::audio && (std::abs (c.pitch) > 0.01f || std::abs (c.stretch - 1.0) > 0.001); });
          },
          [] (Song& s, X x) {
              auto i = firstAudioClip (s);
              if (i < 0)
                  i = addSample (s, x, 3);
              s.playlist[(std::size_t) i].pitch = 1200.0f;
          } },
        { "slice", Kind::you, { "Slice a sound and play it", "Découper un son et le jouer" },
          { "Right-click the audio clip and choose [[Slice to New MIDI Track...]]. Each slice becomes a key: move the notes and you have a new loop. The Slicex and Fruity Slicer instruments do the same from the rack.",
            "Faites un clic droit sur le clip audio et choisissez [[Slice to New MIDI Track...]]. Chaque tranche devient une touche : déplacez les notes et vous avez une nouvelle boucle. Les instruments Slicex et Fruity Slicer font de même depuis le rack." },
          "", "panel:playlist", "panel:playlist" },
        { "analyse", Kind::app, { "Ask a sound what it is", "Demander à un son ce qu'il est" },
          { "[[Tools]] › [[Analyze sample...]] gives the tempo, the key and the loudness of an audio file, and can fit it to the project. Use it on every loop you did not make.",
            "[[Tools]] › [[Analyze sample...]] donne le tempo, la tonalité et le niveau d'un fichier audio, et peut le caler sur le projet. À utiliser pour chaque boucle que vous n'avez pas faite." },
          "", "action:tools.analyseSample", "window:analyseSample", "shown:window:analyseSample" },
    } });

    out.push_back ({ "arrange", 0, 18, { "Arrange", "Arranger" },
                     { "Playlist: from loops to a 24-bar song", "Playlist : des boucles à un morceau de 24 mesures" }, Project::course, {
        { "place", Kind::song, { "Place the patterns", "Poser les patterns" },
          { "In the Playlist ({{panel.playlist}}), pick a pattern in the Picker on the left, take the pencil ({{playlist.tool.pencil}}) and click on a track. One track per instrument: put at least four patterns down.",
            "Dans la Playlist ({{panel.playlist}}), choisissez un pattern dans le Picker à gauche, prenez le crayon ({{playlist.tool.pencil}}) et cliquez sur une piste. Une piste par instrument : posez au moins quatre patterns." },
          "panel.playlist|playlist.tool.pencil|playlist.pickerPanel", "panel:playlist", "panel:playlist", "", [] (S s, S) { return patternsPlaced (s) >= 4; },
          [] (Song& s, X) {
              int track = 0;
              for (const auto p : filledPatterns (s))
                  s.playlist.push_back (patternClip (p, track++, 0, 4));
          } },
        { "paint", Kind::song, { "Paint 24 bars", "Peindre 24 mesures" },
          { "The brush ({{playlist.tool.brush}}) lays clips end to end. Build this shape: 4 bars of chords and bells; 8 bars with beat and bass; 8 bars with everything and the melody; 4 bars of chords and bells to land.",
            "Le pinceau ({{playlist.tool.brush}}) pose des clips bout à bout. Construisez cette forme : 4 mesures d'accords et de cloches ; 8 mesures avec beat et basse ; 8 mesures avec tout et la mélodie ; 4 mesures d'accords et de cloches pour atterrir." },
          "playlist.tool.brush|playlist.zoomAll", "panel:playlist", "panel:playlist", "", [] (S s, S) { return songEnd (s) >= 24 * barT && clips (s, ClipKind::pattern) >= 8; }, [] (Song& s, X) { song::arrange (s); } },
        { "songmode", Kind::song, { "Listen in Song mode", "Écouter en mode Song" },
          { "Press {{transport.toggleMode}} for Song mode, then {{transport.playStop}}. Click the ruler to start from another bar. {{playlist.zoomAll}} shows the whole song.",
            "Appuyez sur {{transport.toggleMode}} pour le mode Song, puis sur {{transport.playStop}}. Cliquez sur la règle pour partir d'une autre mesure. {{playlist.zoomAll}} montre tout le morceau." },
          "transport.toggleMode|transport.playStop|playlist.zoomAll", "", "tip:Song mode|id:toolbar.songMode|panel:toolbarOverflow", "", [] (S s, S) { return s.mode == PlayMode::song; }, [] (Song& s, X) { s.mode = PlayMode::song; } },
        { "unique", Kind::song, { "Change one clip only", "Ne changer qu'un seul clip" },
          { "Clips of the same pattern change together. To vary one, choose [[Make unique]] in its menu: it gets a pattern of its own. Do it on the last beat before the chorus and put a fill in it.",
            "Les clips d'un même pattern changent ensemble. Pour n'en varier qu'un, choisissez [[Make unique]] dans son menu : il reçoit son propre pattern. Faites-le sur le dernier beat avant le refrain et mettez-y une relance." },
          "", "panel:playlist", "panel:playlist", "", [] (S s, S before) { return s.patterns.size() > before.patterns.size(); },
          [] (Song& s, X x) {
              const auto beat = patternOf (s, IK::kick);
              if (beat < 0)
                  return;
              auto copy = s.patterns[(std::size_t) beat];
              copy.name = x.french ? "Beat avant refrain" : "Beat before chorus";
              copy.uid = 0;
              const auto snare = channel (s, IK::snare, "Snare", 0, 0.8f);
              for (const auto step : { 10, 12, 14, 15 })
                  copy.notes.push_back (note (snare, step * stepT, stepT, 60, 0.5f + 0.02f * (float) step));
              copy.sortNotes();
              s.patterns.push_back (std::move (copy));
              for (auto& c : s.playlist.edit())
                  if (c.kind == ClipKind::pattern && c.pattern == beat && c.start == 11 * barT)
                      c.pattern = (int) s.patterns.size() - 1;
          } },
        { "mute", Kind::song, { "Take something away", "Enlever quelque chose" },
          { "Mute a clip with the mute tool ({{playlist.tool.mute}}), or cut one with the knife ({{playlist.tool.knife}}) and mute the end. One bar without bass before the chorus says more than one more instrument.",
            "Rendez un clip muet avec l'outil muet ({{playlist.tool.mute}}), ou coupez-en un avec le couteau ({{playlist.tool.knife}}) et rendez la fin muette. Une mesure sans basse avant le refrain en dit plus qu'un instrument de plus." },
          "playlist.tool.mute|playlist.tool.knife", "panel:playlist", "panel:playlist", "", [] (S s, S) { return anyClip (s, [] (const Clip& c) { return c.muted; }); },
          [] (Song& s, X) {
              const auto b = patternOf (s, IK::tetra);
              for (auto& c : s.playlist.edit())
                  if (c.kind == ClipKind::pattern && c.pattern == b && c.length >= 2 * barT)
                  {
                      auto end = c;
                      end.start = c.end() - barT;
                      end.offset = c.offset + c.length - barT;
                      end.length = barT;
                      end.muted = true;
                      end.uid = 0;
                      c.length -= barT;
                      s.playlist.push_back (end);
                      return;
                  }
              if (! s.playlist.empty())
                  s.playlist[0].muted = true;
          } },
        { "parts", Kind::song, { "Name the parts", "Nommer les parties" },
          { "Turn [[Sections lane]] on in the [[View]] menu of the Playlist and mark Intro, Verse, Chorus and Outro. A section moves, copies and repeats as a whole. Prefer simple flags? {{playlist.markerAdd}} adds a marker.",
            "Activez [[Sections lane]] dans le menu [[View]] de la Playlist et marquez Intro, Couplet, Refrain et Outro. Une section se déplace, se copie et se répète d'un bloc. Vous préférez de simples repères ? {{playlist.markerAdd}} ajoute un marqueur." },
          "playlist.markerAdd", "panel:playlist", "panel:playlist", "", [] (S s, S) { return song::parts (s) >= 4; }, [] (Song& s, X x) { sectionsOver (s, x); } },
    } });

    out.push_back ({ "mix", 0, 20, { "Mix", "Mixer" },
                     { "Every sound in its place, without clipping", "Chaque son à sa place, sans saturer" }, Project::course, {
        { "route", Kind::song, { "Give every channel an insert", "Donner un insert à chaque canal" },
          { "Select the channels that have none and press {{rack.sendToInserts}} in the Channel rack: each goes to a free insert, with its name and color. {{rack.mixerSelectors}} shows the insert numbers.",
            "Sélectionnez les canaux qui n'en ont pas et appuyez sur {{rack.sendToInserts}} dans le Channel Rack : chacun va sur un insert libre, avec son nom et sa couleur. {{rack.mixerSelectors}} affiche les numéros d'insert." },
          "rack.selectAll|rack.sendToInserts|rack.mixerSelectors", "panel:channelRack", "panel:channelRack", "", [] (S s, S) { return channelsRouted (s); },
          [] (Song& s, X) {
              std::set<int> used;
              for (int i = 0; i < (int) s.channels.size(); ++i)
              {
                  auto& c = s.channels[(std::size_t) i];
                  if (c.instrument != IK::audioClip && c.mixerTrack > 0 && ! used.insert (c.mixerTrack).second)
                      c.mixerTrack = 0;
                  insertFor (s, i);
              }
          } },
        { "levels", Kind::song, { "Balance with the faders first", "Équilibrer d'abord aux faders" },
          { "Lower everything, then bring the parts up one by one, starting with the kick. Pan the bells and the melody a little to the sides, and keep the kick and the bass in the middle. Most of a mix is this.",
            "Baissez tout, puis remontez les parties une par une en commençant par la grosse caisse. Écartez un peu les cloches et la mélodie sur les côtés, et gardez grosse caisse et basse au centre. L'essentiel d'un mix est là." },
          "panel.mixer", "panel:mixer", "panel:mixer", "", [] (S s, S before) {
              bool level = false, pan = false;
              for (std::size_t t = 1; t < s.mixer.size(); ++t)
              {
                  level = level || std::abs (s.mixer[t].volume - unityFader) > 0.01f;
                  pan = pan || std::abs (s.mixer[t].pan) > 0.02f;
              }
              for (std::size_t c = 0; c < std::min (s.channels.size(), before.channels.size()); ++c)
                  pan = pan || std::abs (s.channels[c].pan - before.channels[c].pan) > 0.02f;
              return level && pan;
          },
          [] (Song& s, X x) {
              const auto set = [&s] (int ch, float level, float pan) {
                  if (const auto t = insertFor (s, ch); t > 0)
                  {
                      s.mixer[(std::size_t) t].volume = unityFader * level;
                      s.mixer[(std::size_t) t].pan = pan;
                  }
              };
              set (find (s, IK::kick), 0.8f, 0.0f);
              set (find (s, IK::clap), 0.8f, 0.0f);
              set (bass (s), 0.8f, 0.0f);
              set (chords (s, x), 0.62f, 0.0f);
              set (lead (s), 0.62f, 0.15f);
              set (bells (s, x), 0.55f, -0.2f);
          } },
        { "eq", Kind::song, { "Clear the low end", "Dégager le grave" },
          { "On the insert of the chords, click an empty slot and add Facet EQ. Make a low cut around 180 Hz: the bass and the kick get the room back. Do it on every part that does not need lows.",
            "Sur l'insert des accords, cliquez sur un emplacement vide et ajoutez Facet EQ. Coupez le grave vers 180 Hz : la basse et la grosse caisse retrouvent leur place. Faites-le sur chaque partie qui n'a pas besoin de grave." },
          "", "panel:mixer", "id:mixer.slots|panel:mixer", "", [] (S s, S) {
              return anyEffect (s, [] (const EffectSlot& fx, int) { return isEq (fx.kind); }) || std::any_of (s.mixer.begin(), s.mixer.end(), [] (const MixerTrack& m) { return m.eq.active(); });
          },
          [] (Song& s, X x) {
              auto eq = makeEffectSlot (EK::facetEq);
              eq.params[(std::size_t) facet::param (0, 0)] = facet::shapeValue (facet::Shape::lowCut);
              eq.params[(std::size_t) facet::param (0, 1)] = facet::hzValue (180.0);
              eq.params[(std::size_t) facet::param (0, 3)] = facet::qValue (0.71);
              s.mixer[(std::size_t) insertFor (s, chords (s, x))].effects.push_back (std::move (eq));
          } },
        { "duck", Kind::song, { "Let the kick through (sidechain)", "Laisser passer la grosse caisse (sidechain)" },
          { "Put Crest Compressor on the bass. Select the insert of the kick, then on the send of the bass choose [[Sidechain to this track]]. In the compressor, take the kick as its side input: the bass steps back at each hit.",
            "Mettez Crest Compressor sur la basse. Sélectionnez l'insert de la grosse caisse, puis sur l'envoi de la basse choisissez [[Sidechain to this track]]. Dans le compresseur, prenez la grosse caisse comme entrée latérale : la basse s'efface à chaque coup." },
          "", "panel:mixer", "panel:mixer", "", [] (S s, S) { return anyEffect (s, [] (const EffectSlot& fx, int t) { return fx.sidechain > 0 && fx.sidechain != t; }); },
          [] (Song& s, X) {
              auto comp = makeEffectSlot (EK::crestCompressor);
              const auto k = find (s, IK::kick);
              if (k < 0)
                  return;
              comp.sidechain = insertFor (s, k);
              s.mixer[(std::size_t) insertFor (s, bass (s))].effects.push_back (std::move (comp));
          } },
        { "reverb", Kind::song, { "One reverb for everyone", "Une seule réverbe pour tous" },
          { "Put Epoch Verb on an empty insert and call it Reverb, fully wet. Then select the chords, the bells and the melody, and turn up the send knob under that insert. One shared room glues the parts together and costs one effect.",
            "Mettez Epoch Verb sur un insert vide appelé Reverb, sans son direct. Sélectionnez ensuite les accords, les cloches et la mélodie, et montez le bouton d'envoi sous cet insert. Une pièce commune soude les parties et ne coûte qu'un effet." },
          "", "panel:mixer", "panel:mixer", "", [] (S s, S) { return anyEffect (s, [&s] (const EffectSlot& fx, int t) { return isReverb (fx.kind) && receives (s, t); }); },
          [] (Song& s, X x) {
              const auto t = freeInsert (s, "Reverb", 0xff3aa3a0);
              if (t <= 0)
                  return;
              s.mixer[(std::size_t) t].effects.push_back (makeEffectSlot (EK::epochVerb));
              send (s, insertFor (s, chords (s, x)), t, 0.25f);
              send (s, insertFor (s, bells (s, x)), t, 0.4f);
              send (s, insertFor (s, lead (s)), t, 0.3f);
          } },
        { "echo", Kind::song, { "An echo for the melody", "Un écho pour la mélodie" },
          { "Add Echoform to the melody and turn its slot mix knob down to about a quarter. The light of the slot switches it off: compare with and without, at the same loudness.",
            "Ajoutez Echoform à la mélodie et baissez le bouton de mélange de son emplacement vers un quart. Le voyant de l'emplacement le coupe : comparez avec et sans, au même niveau." },
          "", "panel:mixer", "id:mixer.slots|panel:mixer", "", [] (S s, S) { return anyEffect (s, [] (const EffectSlot& fx, int) { return isEcho (fx.kind); }); },
          [] (Song& s, X) {
              auto echo = makeEffectSlot (EK::echoform);
              echo.mix = 0.25f;
              s.mixer[(std::size_t) insertFor (s, lead (s))].effects.push_back (std::move (echo));
          } },
        { "master", Kind::you, { "Watch the Master", "Surveiller le Master" },
          { "Play the loudest part. The limiter on the Master should only catch a few peaks: if it works all the time, lower the inserts, not the limiter. Turn [[Loudness meter beside the Master (LYNX)]] on in the menu of the Mixer to read the loudness.",
            "Jouez la partie la plus forte. Le limiteur du Master ne doit retenir que quelques crêtes : s'il travaille sans arrêt, baissez les inserts, pas le limiteur. Activez [[Loudness meter beside the Master (LYNX)]] dans le menu du Mixer pour lire la sonie." },
          "", "panel:mixer", "panel:mixer" },
    } });

    out.push_back ({ "finish", 0, 15, { "Automate and export", "Automatiser et exporter" },
                     { "The last movement, then a file to share", "Le dernier mouvement, puis un fichier à partager" }, Project::course, {
        { "automation", Kind::song, { "Automate a filter", "Automatiser un filtre" },
          { "On the insert of the chords, add the Filter effect. Right-click its cutoff and choose [[Create automation clip]]: a clip appears in the Playlist, and the knob now obeys it.",
            "Sur l'insert des accords, ajoutez l'effet Filter. Faites un clic droit sur sa coupure et choisissez [[Create automation clip]] : un clip apparaît dans la Playlist, et le bouton lui obéit désormais." },
          "", "panel:mixer", "panel:mixer", "", [] (S s, S) { return ! s.automations.empty() && clips (s, ClipKind::automation) > 0; },
          [] (Song& s, X x) {
              const auto t = insertFor (s, chords (s, x));
              auto& effects = s.mixer[(std::size_t) t].effects;
              effects.push_back (makeEffectSlot (EK::filter));
              const auto slot = (int) effects.size() - 1;
              int cutoff = 0;
              const auto& info = effectInfo (EK::filter);
              for (int i = 0; i < (int) info.params.size(); ++i)
                  if (std::string (info.params[(std::size_t) i].name).find ("utoff") != std::string::npos)
                      cutoff = i;
              automate (s, { AutomationTargetKind::effectParam, t, slot, cutoff }, x.french ? "Filtre accords" : "Chord filter", { { 0, 0.45f }, { 12 * barT, 0.45f } }, 0);
          } },
        { "curve", Kind::song, { "Draw the curve", "Dessiner la courbe" },
          { "In the clip, right-click to add points: closed at the start of the intro, open when the chorus comes. Hold Alt and drag a segment to bend it. The whole song now opens up slowly.",
            "Dans le clip, un clic droit ajoute des points : fermé au début de l'intro, ouvert quand arrive le refrain. Gardez Alt et tirez un segment pour le courber. Tout le morceau s'ouvre alors lentement." },
          "", "panel:playlist", "panel:playlist", "", [] (S s, S) {
              return std::any_of (s.automations.begin(), s.automations.end(), [] (const Automation& a) {
                  float low = 2.0f, high = -1.0f;
                  for (const auto& p : a.points)
                  {
                      low = std::min (low, p.value);
                      high = std::max (high, p.value);
                  }
                  return a.points.size() >= 2 && high - low > 0.05f;
              });
          },
          [] (Song& s, X) {
              if (s.automations.empty())
                  automate (s, { AutomationTargetKind::mixerVolume, 0, 0, 0 }, "Master", { { 0, unityFader }, { 12 * barT, unityFader } }, 0);
              auto& a = s.automations[0];
              const auto end = std::max<std::int64_t> (4 * barT, a.points[a.points.size() - 1].tick);
              const auto top = a.target.kind == AutomationTargetKind::mixerVolume ? unityFader : 0.95f;
              a.points = std::vector<AutomationPoint> { { 0, top * 0.45f }, { end * 2 / 3, top * 0.65f, 0.3f }, { end, top } };
          } },
        { "live", Kind::you, { "Record a knob by hand", "Enregistrer un bouton à la main" },
          { "Press {{transport.record}}, choose [[Notes and automation]], start in Song mode and turn a knob: the move is written as an automation clip. A hand gives curves you would not draw. Undo if you do not like it.",
            "Appuyez sur {{transport.record}}, choisissez [[Notes and automation]], lancez en mode Song et tournez un bouton : le geste s'écrit en clip d'automation. La main donne des courbes que l'on ne dessinerait pas. Annulez si cela ne vous plaît pas." },
          "transport.record", "panel:playlist", "tip:Record|id:toolbar.record|panel:toolbarOverflow" },
        { "version", Kind::app, { "Keep a version", "Garder une version" },
          { "{{file.saveNewVersion}} saves under the next number and leaves the previous file alone. Do it before every big change: it costs nothing and frees you to try.",
            "{{file.saveNewVersion}} enregistre sous le numéro suivant et laisse le fichier précédent intact. Faites-le avant chaque grand changement : cela ne coûte rien et libère pour essayer." },
          "file.saveNewVersion", "action:file.saveNewVersion", "tip:Save project|panel:toolbarOverflow", "action:file.saveNewVersion" },
        { "collect", Kind::you, { "Gather the files", "Rassembler les fichiers" },
          { "[[File]] › [[Collect all and save]] copies every sample the song uses into its folder. The project then opens on another computer, or in five years.",
            "[[File]] › [[Collect all and save]] copie dans le dossier du morceau tous les samples qu'il utilise. Le projet s'ouvrira alors sur un autre ordinateur, ou dans cinq ans." },
          "", "", "tip:Save project|panel:toolbarOverflow" },
        { "export", Kind::app, { "Export the song", "Exporter le morceau" },
          { "{{file.exportWav}} makes a WAV: 24 bits, with [[Leave remainder]] so the reverb rings out. That is the file to keep. {{file.exportMp3}} makes an MP3 to send. Your first song is done: listen to it on another device.",
            "{{file.exportWav}} crée un WAV : 24 bits, avec [[Leave remainder]] pour laisser la réverbe s'éteindre. C'est le fichier à garder. {{file.exportMp3}} crée un MP3 à envoyer. Votre premier morceau est fini : écoutez-le sur un autre appareil." },
          "file.exportWav|file.exportMp3", "action:file.exportWav", "tip:Export audio|panel:toolbarOverflow", "action:file.exportWav|action:file.exportMp3|action:file.export" },
    } });

    return out;
}
} // namespace lynx::course
