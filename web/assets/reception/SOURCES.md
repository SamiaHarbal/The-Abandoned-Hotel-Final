# Ressources de la reception

Aucun modele, image, son ou code tiers supplementaire n'est distribue.

Les huit textures 512 x 512 (bois, papier peint, carrelage, tissu, surface neutre,
plafond, tapis et papier) sont creees en memoire par ReceptionDecor::load(),
avec les formules deterministes de ReceptionMaterials.h.
Les maillages et les paysages des tableaux sont des creations procedurales
originales du projet. Aucun fichier de texture externe n'est necessaire.
Les shaders GLSL 330 sont ecrits pour ce projet.

Une recherche de textures ambientCG a ete effectuee, mais le telechargement
etait inaccessible dans l'environnement. AUCUN asset ambientCG n'est inclus.
References examinees :
- https://ambientcg.com/view?id=Wood049
- https://docs.ambientcg.com/license/ (CC0)

Le rendu utilise la dependance raylib existante (licence zlib/libpng).
Il ne s'agit pas d'un rendu PBR : eclairage diffus local, projection triplanaire,
brume reduite (3 % maximum), sans normal maps. Les ombres de la reception
utilisent des volumes simplifies fixes (comptoir et plateaux des tables),
pas une shadow map ni une simulation complete du mobilier.
Telephone, cloche, registre, peintures inclinees et accessoires sont originaux,
construits dans le code. Aucune nouvelle ressource externe n'est utilisee.
