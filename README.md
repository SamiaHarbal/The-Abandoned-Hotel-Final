# The Abandoned Hotel — Prototype Partie B en 3D (raylib)

Ce dossier est une **demonstration 3D autonome**, en C++17, creee pour illustrer les salles et les interactions de la Partie B. **Ce n'est pas encore la version du jeu de votre binome.** Il ne remplace aucune de vos 8 classes POO existantes.

## Ce qui fonctionne dans la demonstration

- Une reception 3D (Salle 1) avec 5 pieces de puzzle, une question pour un indice, une cle et une porte.
- Une chambre 13 (Salle 2) avec coffre, enigme, porte et conservation des bonus.
- Un sous-sol (Salle 3) avec bombe entierement fictive, 3 questions, sac / carte d'acces, porte de sortie.
- Navigation en 3D avec camera a la premiere personne, souris, WASD, touches E et TAB.
- Compteur par salle, progression, messages et ecran victoire / defaite.
- Aucune texture ni modele externe requis : le decor est compose de formes raylib simples, modifiables plus tard.

## Fichiers

- `PartieB3D/ScenePartieB3D.h` : interface de la visualisation 3D, etat a afficher et actions envoyees au jeu.
- `PartieB3D/ScenePartieB3D.cpp` : murs, sol, meubles, objets, camera et affichage des informations.
- `PartieB3D/DemoPartieB3D.cpp` : main *uniquement pour les essais independants*. Il contient des regles **simplifiees pour la demonstration**, qui seront remplacees plus tard par vos classes POO.
- `CMakeLists.txt` : permet de generer une solution Visual Studio 2022 en Debug x64 avec raylib.
- `CONTRAT_INTEGRATION.md` : comment brancher la visualisation aux classes POO, sans toucher a la Partie A.

## Ouvrir avec Visual Studio 2022

1. Garder le dossier de la demo **en dehors du depot partage**, pour eviter un conflit avec le main du jeu commun.
2. Installer si besoin les composants **Developpement Desktop en C++** et **outils CMake pour Windows** dans Visual Studio Installer.
3. Ouvrir Visual Studio 2022, puis `Fichier > Ouvrir > Dossier` et choisir ce dossier.
4. Visual Studio detecte `CMakeLists.txt` et configure le projet. Si raylib n'est pas installee, CMake essaie de la recuperer sur GitHub (connexion Internet necessaire).
5. Selectionner la cible `DemoPartieB3D`, puis `Debug` et `x64`. Construire le projet.
6. Lancer uniquement sur un ordinateur ou l'execution est autorisee. Si la strategie de securite Windows bloque le programme, **ne pas contourner la protection** : demander l'autorisation au responsable informatique ou essayer sur un poste autorise.

Equivalent si CMake est disponible en ligne de commande dans le terminal developpeur Visual Studio 2022 :

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug --target DemoPartieB3D
```

L'executable, apres compilation reussie, se trouve generalement dans `build/Debug/DemoPartieB3D.exe`.

## Commandes

- `W A S D` : avancer / reculer / se deplacer sur les cotes.
- `Souris` : regarder autour.
- `E` : interagir lorsque le message apparait au centre de l'ecran.
- `1, 2, 3` : repondre a une question affichee.
- `TAB` : liberer / reprendre la souris (clic gauche pour la reprendre egalement).
- `SHIFT` : courir.
- `R` : recommencer.

## Limites importantes

- La demonstration n'utilise pas encore les *vraies* methodes de `Puzzle`, `Salle1`, `Salle2`, `Salle3`, `Question`, `Bombe`, `Sablier` : nous n'avons pas leurs fichiers sources dans cet environnement. L'integration se fera apres examen des signatures.
- Les interactions raylib renvoient un `Action3D` ; le controle des regles du jeu doit rester dans vos classes POO.
- La geometrie est un prototype simple avec limites de salle, sans moteur physique ni vraies collisions avec les meubles.
- L'execution et le rendu n'ont pas pu etre verifies ici : raylib n'est pas installee dans l'environnement de generation. Une verification de syntaxe du C++ a ete faite avec des declarations de test, pas un test graphique reel.
- Le jeu 3D de la binome ne doit pas etre ecrase. Une seule boucle de jeu et un seul `main()` doivent exister dans la version finale.

**Important pour GitHub :** le zip fourni ici n'a pas ete pushe dans votre depot. Il faut d'abord le tester en local et convenir du branchement avec votre binome.
