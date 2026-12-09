<div align="center">

<img src="Banniere_SAIC.png" width="440" alt="S.A.I.C. — Système anti-intrusion canine">

**Un radar détecte une approche. Derrière la porte, on entend un chien réagir.**

**[Commencer le montage](fabrication/README.md#matériel)** · [Télécharger les pièces 3D](fabrication/revision-120x80/README.md#fichiers-3d) · [Dépanner](fabrication/README.md#dépannage)

</div>

![Révision mécanique du S.A.I.C. avec le tiroir audio et le module radar séparé](fabrication/revision-120x80/apercu-deux-modules.jpg)

## Découvrir

Le S.A.I.C. est un dispositif de **dissuasion sonore** pour une entrée. Le radar surveille une zone définie. Quand une présence est détectée et que le dispositif est armé, un ESP32 lance une scène audio derrière la porte. Des aboiements, des grognements, des pas et des griffes se mêlent pour donner l’impression qu’un chien se déplace à l’intérieur.

| Détecter | Décider | Diffuser |
| --- | --- | --- |
| Le radar **HLK-LD2410C** repère une présence dans la zone réglée. | L’**ESP32** vérifie que le dispositif est armé et déclenche une scène. | Le **DFPlayer Mini** lit le MP3 sur microSD et le haut-parleur le diffuse à l’intérieur. |

## Fabriquer

- **Sur l’établi** — Un ESP32, le radar et deux pistes audio suffisent pour vérifier le déclenchement. [Matériel et câblage](fabrication/README.md#matériel)
- **Avec deux boîtiers** — Le tiroir audio prend une plaque de **120 × 80 mm**. Le radar reste dehors sur batterie, dans une boîte Diall, avec un second ESP32. [Montage des deux modules](fabrication/revision-120x80/README.md)

## Boîtier 3D

Le tiroir coulissant maintient la plaque par ses bords et se loge dans la coque Claude. Le radar est monté verticalement dans son berceau ChatGPT, contre la paroi de la boîte de dérivation. La nouvelle révision comprend le tiroir, le support ESP32 et le berceau à réutiliser ou à imprimer.

[Assemblage Blender à deux scènes](fabrication/revision-120x80/SAIC_Protoboard_120x80_Radar_Diall.blend) · [Pièces à imprimer](fabrication/revision-120x80/README.md#fichiers-3d)

## Réparer

Commence par isoler le symptôme. Si le radar détecte mais que le son ne part pas, vérifie d’abord la carte microSD et la liaison du lecteur. Si le son grésille, contrôle les tensions pendant la lecture. Le tableau de dépannage suit la chaîne, de la détection au haut-parleur. [Trouver la panne](fabrication/README.md#dépannage)

> Le guide permet de démarrer sur l’établi. La portée, le volume porte fermée et l’autonomie de la variante à deux boîtiers restent à mesurer sur ton installation.
