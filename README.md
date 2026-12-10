<div align="center">

<img src="Banniere_SAIC.png" width="360" alt="S.A.I.C. — Système anti-intrusion canine">

**Un radar détecte une approche. Derrière la porte, on entend un chien réagir.**

**[🔧 Monter le S.A.I.C.](fabrication/README.md)** · [📡 Programmer les ESP32](firmware/README.md) · [📐 Galerie 3D et STL](fabrication/revision-120x80/README.md#galerie-3d) · [🧰 Dépanner](fabrication/README.md#dépannage)

</div>

![Révision mécanique du S.A.I.C. avec le tiroir audio et le module radar séparé](fabrication/revision-120x80/apercu-deux-modules.jpg)

## Découvrir

Le S.A.I.C. est un dispositif de **dissuasion sonore** pour une entrée. Le radar surveille une zone définie. Quand une présence est détectée et que le dispositif est armé, un ESP32 lance une scène audio derrière la porte. Des aboiements, des grognements, des pas et des griffes se mêlent pour donner l’impression qu’un chien se déplace à l’intérieur.

| Détecter | Décider | Diffuser |
| --- | --- | --- |
| Le radar **HLK-LD2410C** repère une présence dans la zone réglée. | L’**ESP32 audio** lit l’état transmis par le module extérieur et tient compte de l’interrupteur d’armement. | Le **DFPlayer Mini** lit le MP3 sur microSD et le haut-parleur le diffuse à l’intérieur. |

## Fabriquer

**État du projet** · Les programmes pour l’établi et pour les deux boîtiers sont disponibles. La variante radio reste à valider sur le montage physique. [Checklist sur table et porte fermée](fabrication/ESSAIS.md) · [Mesures à transmettre](fabrication/ESSAIS.md#mesures-%C3%A0-transmettre)

- **Sur l’établi** — Un ESP32, le radar et deux pistes audio permettent de vérifier le déclenchement avec la chaîne audio. [Matériel et câblage](fabrication/README.md#matériel)
- **Avec deux boîtiers** — Le tiroir audio prend une plaque de **120 × 80 mm**. Le radar reste dehors sur batterie, dans une boîte Diall, avec un second ESP32. [Alimentation des deux boîtiers](fabrication/ALIMENTATION.md) · [Appairage ESP-NOW](firmware/README.md#appairer-les-deux-cartes) · [🔋 Support de batterie et gabarit](fabrication/revision-120x80/support-batterie/README.md)

## Boîtier 3D

Le tiroir coulissant maintient la plaque par ses bords dans la coque audio. Le radar est monté verticalement contre la paroi de la boîte de dérivation. Le dossier 3D rassemble le tiroir, la coque, la grille du haut-parleur et les supports du module extérieur. [Télécharger le ZIP des STL de la version 0.2.0](https://github.com/pasleopbelluye/systeme-anti-intrusion-canine/releases/download/v0.2.0/SAIC-STL-v0.2.0.zip)

![Animation du tiroir qui coulisse pour donner accès à la protoboard et à ses modules](fabrication/revision-120x80/galerie/tiroir-coulissant.gif)

*Animation du modèle 3D montrant l’accès à l’électronique par l’arrière.*

[Voir les détails en images](fabrication/revision-120x80/README.md#galerie-3d) · [Assemblage Blender](fabrication/revision-120x80/SAIC_Protoboard_120x80_Radar_Diall.blend) · [Voir les STL pièce par pièce](fabrication/revision-120x80/README.md#fichiers-3d)

## Réparer

Commence par isoler le symptôme. Si le radar détecte mais que le son ne part pas, vérifie d’abord la carte microSD et la liaison du lecteur. Si le son grésille, contrôle les tensions pendant la lecture. Le tableau de dépannage suit la chaîne, de la détection au haut-parleur. [Trouver la panne](fabrication/README.md#dépannage)

> Le guide permet de démarrer sur l’établi. La portée, le volume porte fermée et l’autonomie de la variante à deux boîtiers font partie des [essais à réaliser sur le montage physique](fabrication/ESSAIS.md#essais-%C3%A0-r%C3%A9aliser-sur-le-montage-r%C3%A9el).

[Licences et crédits](LICENCES.md)
