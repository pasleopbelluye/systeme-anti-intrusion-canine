<div align="center">

![S.A.I.C. — Système anti-intrusion canine](Banniere_SAIC.png)

**Un radar détecte une approche. Derrière la porte, on entend un chien réagir.**

[Découvrir](#découvrir) · [Fabriquer](fabrication/README.md) · [Explorer le boîtier 3D](#boîtier-3d) · [Dépanner](fabrication/README.md#dépannage)

</div>

## Découvrir

Le S.A.I.C. est un dispositif de **dissuasion sonore** pour une entrée. Le radar surveille une zone définie. Quand une présence est détectée et que le dispositif est armé, un ESP32 lance une scène audio derrière la porte. Des aboiements, des grognements, des pas et des griffes se mêlent pour donner l’impression qu’un chien se déplace à l’intérieur.

| Détecter | Décider | Diffuser |
| --- | --- | --- |
| Le radar **HLK-LD2410C** repère une présence dans la zone réglée. | L’**ESP32** vérifie que le dispositif est armé et déclenche une scène. | Le **DFPlayer Mini** lit le MP3 sur microSD et le haut-parleur le diffuse à l’intérieur. |

## Fabriquer

Le **montage à un ESP32** permet d’essayer le radar, le lecteur et le haut-parleur sur l’établi. Lorsque la porte atténue la détection, la variante **à deux boîtiers** place le radar dehors et transmet la présence au boîtier audio par ESP-NOW.

Le guide donne la liste du matériel, le câblage broche par broche, un exemple Arduino pour le montage filaire et les essais à réaliser avant l’installation. [Suivre le guide de fabrication](fabrication/README.md#matériel)

## Boîtier 3D

<img src="fabrication/01_ensemble.png" width="560" alt="Boîtier S.A.I.C. assemblé, version Claude">

Le **modèle Claude** réunit le haut-parleur et les cartes dans un boîtier imprimable. Le tiroir arrière donne accès à l’électronique pour vérifier un branchement ou remplacer un module. Les quatre pièces peuvent être imprimées séparément.

[Ouvrir le fichier Blender](fabrication/SAIC_Boitier.blend) · [Voir l’éclaté et les STL](fabrication/README.md#boîtier-3d)

## Réparer

Commence par isoler le symptôme. Si le radar détecte mais que le son ne part pas, vérifie d’abord la carte microSD et la liaison du lecteur. Si le son grésille, contrôle les tensions pendant la lecture. Le tableau de dépannage suit la chaîne, de la détection au haut-parleur. [Trouver la panne](fabrication/README.md#dépannage)

> Le guide permet de démarrer sur l’établi. La portée, le volume porte fermée et l’autonomie de la variante à deux boîtiers restent à mesurer sur ton installation.
