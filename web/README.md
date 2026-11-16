# The Abandoned Hotel 3D — copie Web

La version Web utilise les huit classes de `../ClassesPOO` et l'adaptateur commun
`../PartieB3D/DemoJeuPOO.h`. `src/` conserve les scenes, decors, materiaux et adaptations
navigateur. Le script compile les classes directement, sans recopier leur logique.
Les regles jouables et les durees 180 / 140 / 180 secondes sont conservees.

## Compiler depuis Windows

Dans un terminal normal ouvert à la racine du projet :

```bat
web\build-web.cmd
```

Le script utilise Ubuntu WSL et charge `$HOME/emsdk/emsdk_env.sh` si nécessaire. Il utilise la raylib Web existante sous `/home/salah/raylib-web-build`, sans téléchargement ni recompilation de raylib. Les sorties sont `web/dist/index.html`, `index.js`, `index.wasm`, `index.data`.

Depuis Ubuntu WSL, dans le dossier `web` du projet :

```bash
bash build.sh 2>&1 | tee build.log
```

Pour une installation différente, définir `EMSDK_ENV`, `RAYLIB_WEB_DIR`, ou explicitement `RAYLIB_LIB` et `RAYLIB_INCLUDE` (répertoire contenant raylib.h et raymath.h). Utiliser Emscripten 3.1.69 comme pour la bibliothèque précompilée ; le script affiche la version effective. raylib doit avoir été compilée avec PLATFORM_WEB et OpenGL ES 2.0 pour ces shaders GLSL ES 1.00.

## Lancer dans Chrome

Après compilation réussie :

```bat
web\lancer-web.cmd
```

Ouvrir http://localhost:8000 dans Chrome. Python doit être installé et accessible avec `python`. Le serveur écoute uniquement sur la machine locale. Garder le terminal ouvert ; Ctrl+C l'arrête. Ne pas ouvrir index.html avec file://. Aucun changement de pare-feu ou de protection Windows n'est nécessaire.

Cliquer sur le canvas pour autoriser la capture de souris. Échap libère la souris sans arrêter le jeu ; recliquer pour reprendre. WASD/flèches, Maj pour courir, E pour interagir, 1/2/3 pour répondre, R pour recommencer. Le chronomètre conserve le comportement original et continue pendant les questions.

## Adaptations

- `emscripten_set_main_loop_arg` appelle une image par rafraîchissement navigateur. L'état du jeu a une durée de vie statique. Aucun while bloquant ni Asyncify.
- Capture initiale uniquement au clic ; synchronisation avec le verrouillage effectif du navigateur après Échap.
- Shaders GLSL ES 1.00 : attributs/varyings, précision explicite, texture2D, gl_FragColor et remplacement du mix booléen incompatible ES 1.00. Éclairage et matériaux conservés.
- `--preload-file assets@/assets` fournit les chemins originaux dans le système de fichiers virtuel avant main. Les textures procédurales restent générées par le jeu.
- Mémoire extensible et pile de 8 Mio ; GLFW Web ; aucun thread ni en-tête COOP/COEP requis.

Références : [boucle Emscripten](https://emscripten.org/docs/api_reference/emscripten.h.html), [préchargement des fichiers](https://emscripten.org/docs/porting/files/packaging_files.html).

## Vérification effectuée le 15 novembre 2026

- SHA-256 des sources originales, du CMake racine, de DemoPartieB3D_Web.cpp préexistant et des assets : aucun changement. Empreintes dans `original-sha256.json`. Aucun fichier supprimé.
- Syntaxe Python du serveur : valide. Copies des géométries des salles, état de jeu et matériaux : identiques aux originaux.
- Conversion statique des shaders contrôlée ; cela ne constitue pas une compilation GPU.
- Compilation tentée via `build-web.cmd` : bloquée avant Emscripten par **Wsl/Service/E_ACCESSDENIED (Accès refusé)** dans cette session. Aucun diagnostic C++/éditeur de liens disponible et aucun binaire Web produit ou annoncé comme validé.
- Test Chrome non effectué : dépend de la compilation. Aucune protection Windows modifiée.

Après compilation, vérifier dans Chrome (F12, Console et Network) : absence de 404 sur .wasm/.data, absence d'erreur de shader ; capture/libération/reprise souris ; cinq pièces puis clé et porte ; coffre et énigme en chambre 13 ; trois réponses, carte et sortie au sous-sol ; expiration du chronomètre, victoire, défaite et redémarrage R. Tester aussi les mauvaises réponses et les portes verrouillées.


## Integration POO (verification actuelle)

`build.sh` compile aussi les huit `.cpp` de `ClassesPOO`. Les chemins d'inclusion
placent `web/src` avant `PartieB3D` pour utiliser la scene Web (avec ReceptionDecor).
Le fichier partage inclut donc `<ScenePartieB3D.h>` via ces chemins.

Compilation retentee apres integration : blocage WSL `Wsl/Service/E_ACCESSDENIED`
avant Emscripten. La compilation Web et le fonctionnement Chrome restent a verifier
sur une session ayant acces a WSL ; les anciens fichiers `dist/` ne valident pas
la presente integration. Le journal est `../out/integration-poo/compilation-web.log`.
