# Contrat d'integration avec la Partie A

## Repartition des responsabilites

**Partie A (binome)** : un seul `main`, `Jeu`, `Joueur`, `ObjetInteractif`, `Interface`, ouverture de fenetre, rendu general, chargement de ressources, transitions, inventaire definitif, camera/entrees du joueur.

**Partie B (toi)** : progression du puzzle, enigmes, questions, temps des salles, bombe fictive et conditions de reussite. La visualisation proposee dessine des prototypes des trois salles et detecte les interactions.

## 1. Ce que fournit le module

L'objet `hotel3d::ScenePartieB3D` expose :

```cpp
ScenePartieB3D scene;
scene.actualiser(GetFrameTime(), etat); // Lecture clavier/souris et detection des objets
hotel3d::Action3D action = scene.prendreAction(); // Action demandee par le joueur
scene.dessiner(etat);                // Rendu 3D + HUD, entre BeginDrawing/EndDrawing
```

`EtatAffichage` est une structure **en lecture**. Ses champs doivent etre remplis a partir des VRAIES classes du jeu. La scene n'incremente jamais un puzzle, ne desamorce jamais la bombe et ne change pas de salle a elle seule.

## 2. Exemples de branchements a realiser

- Quand `action.type == TypeAction::RamasserPiece`, verifier que `action.indice` correspond a une piece non ramassee dans la scene ; appeler ensuite `Puzzle::ajouterPiece()` (methode deja evoquee dans votre classe). Mettre a jour `etat.piecesTrouvees` et `etat.piecesRecuperees[index]`.
- Quand `action.type == TypeAction::OuvrirPorte`, demander a votre `Salle1/2/3` si la sortie est autorisee (avec vos noms de methodes reels) ; si oui, `Jeu` change la salle active puis appelle `scene.entrerDansSalle(...)`.
- Pour les questions, l'interface de la binome affichera le texte et la saisie. La Partie B verifiera la reponse avec `Question`, puis mettra a jour `EtatAffichage`.
- Pour le sablier, ne calculer le temps qu'une seule fois dans `Sablier`. Remplir `etat.secondesRestantes` a partir du resultat obtenu (ex. `getTempsRestant()`).
- L'inventaire et les objets ramasses doivent etre synchronises avec `Joueur` et `ObjetInteractif` de la Partie A.

**Ne pas** recopier le contenu de `DemoPartieB3D.cpp` dans le `main` partage. Ce fichier sert seulement a illustrer les actions possibles.

## 3. Point d'attention camera

La scene de demonstration inclut une camera independante pour etre essayee avant l'integration. Si la Partie A a deja sa propre camera, **utiliser sa camera** et adapter `ScenePartieB3D` pour dessiner la geometrie et proposer les interactions, plutot que conserver deux controles concurrents.

## 4. Point d'attention Visual Studio / raylib

- La demo CMake Visual Studio 2022 cible le toolset installe (generalement v143).
- Le depot commun signalait `v145` : ne pas remplacer globalement les parametres de la binome pour compiler cette demo.
- Avant une fusion, choisir une configuration raylib et un toolset compatibles pour toutes les deux.
- Eviter de fusionner en aveugle les `.vcxproj` ou `.vcxproj.filters` des deux branches.


## Integration POO des demonstrations

Les executables natif et Web partagent maintenant `PartieB3D/DemoJeuPOO.h`.
Cet adaptateur utilise Salle1, Salle2 et Salle3 via leur classe mere Salle,
et synchronise les valeurs de lecture d'EtatAffichage apres les actions.
Puzzle compte les pieces, Question valide les choix et Bombe suit le defi final.
Les signatures de ScenePartieB3D, Action3D et EtatAffichage restent inchangees.
Aucun fichier de la Partie A n'est remplace ; elle conserve son main et ses interfaces.

Les methodes et constructeurs existants des classes sont conserves. Salle2 propose
un constructeur supplementaire avec les questions du jeu 3D : une enigme et coffre
facultatif. Son constructeur initial conserve les deux enigmes et les deux objets.
Salle1 assemble automatiquement le puzzle via l'adaptateur apres la cinquieme piece,
sans ajouter une nouvelle interaction. Le bonus Salle1 est evalue au passage de porte,
comme avant, et non a la simple collecte de la cle.

Sablier garde son API chrono et propose un mode par images pour les demonstrations :
Salle::actualiserTemps transmet le dt borne a 0,2 seconde, y compris pendant les
questions. Le chronometre n'est calcule qu'a cet endroit. Les durees sont 180, 140,
180 secondes et une mauvaise reponse a l'indice retire 10 secondes. Les trois salles declenchent GAME OVER a zero, y compris pendant une question
ou apres une penalite. Les deplacements et interactions sont bloques apres la defaite.
La troisieme impose de sortir avant zero, meme apres desamorcage.
R reconstruit les trois modeles et reinitialise la question affichee.

Pour compiler localement avec la raylib deja presente dans le projet :

```powershell
cmake -S . -B out/build/integration-poo -G "Visual Studio 17 2022" -A x64 -DFETCHCONTENT_SOURCE_DIR_RAYLIB="$PWD/out/build/x64-Release/_deps/raylib-src"
cmake --build out/build/integration-poo --config Release -- /m:1
ctest --test-dir out/build/integration-poo -C Release --output-on-failure
```

Lancer la demo depuis la racine du projet pour conserver les chemins relatifs assets.
Les verifications de regression sont dans `tests/IntegrationPOO.cpp`.
