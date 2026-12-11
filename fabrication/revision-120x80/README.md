# Révision mécanique S.A.I.C. 120 × 80 mm

[Accueil](../../README.md) · [Câblage](../README.md#câblage) · [Pièces 3D](#fichiers-3d) · [Galerie](#galerie-3d) · [Dépannage](../README.md#dépannage)

**Deux modules**. La coque intérieure reçoit un tiroir équipé d’une plaque de prototypage de 120 × 80 mm. La boîte extérieure abrite le radar BLE vertical et sa batterie.

## Fichiers 3D

[Télécharger tous les STL dans un ZIP](https://github.com/pasleopbelluye/systeme-anti-intrusion-canine/releases/download/v0.3.0/SAIC-STL-v0.3.0.zip) · [Version ESP-NOW antérieure](https://github.com/pasleopbelluye/systeme-anti-intrusion-canine/releases/tag/v0.2.0)

| Fichier | Usage |
| --- | --- |
| [Assemblage Blender](SAIC_Protoboard_120x80_Radar_Diall.blend) | Scène audio et scène du radar BLE sur batterie, à l’échelle millimétrique |
| [Tiroir 120 × 80 mm](Tiroir_120x80_D11.stl) | Pièce à imprimer pour monter la protoboard dans la coque audio |
| [Support de batterie vissé](support-batterie/Support_batterie_Diall_3013BD_V1.stl) et [gabarit des vis](support-batterie/Gabarit_vis_Diall_3013BD.stl) | Prototype pour la Diall 3013BD. Essaie le gabarit sur les bossages avant d’imprimer le support. |
| [Berceau radar vertical](Berceau_Radar_Vertical.stl) | Réutiliser la pièce existante ou imprimer ce STL pour une nouvelle installation |
| [Coque audio](Corps_Principal.stl) et [grille du haut-parleur](Grille_HP.stl) | À reprendre pour fabriquer l’enceinte audio |

## Monter le tiroir audio

![Tiroir coulissant ouvert montrant la protoboard et ses modules](01_Tiroir_120x80.png)

1. Place l’ESP32, le lecteur microSD, l’amplificateur et le convertisseur sur la plaque. La CAO représente une plaque de 1,6 mm et laisse 8,5 mm sous la carte. Vérifie la hauteur des soudures et du faisceau de ton montage.
2. Maintiens les bords avec quatre vis nylon M2,5 courtes et des rondelles isolantes Ø9 mm. Le perçage **Ø11 mm** sert au passage d’alimentation du radar dans la variante filaire. Dans le montage radio, le radar est alimenté dans sa boîte extérieure. [Explication du passage Ø11 mm](../ALIMENTATION.md#passage-arri%C3%A8re-du-tiroir) Les quatre encoches ouvertes reprennent les vis M3 de la coque audio.
3. Fais coulisser le tiroir à la main avec le faisceau en place. Vérifie le rayon de courbure des fils et l’accès à l’USB et à la microSD en sortant le tiroir.

## Monter le radar extérieur

![Nouvelle implantation indicative avec le support de batterie vissé, le radar et le câble 5 V](support-batterie/Batterie_dans_boite.png)

- **Boîte Diall 3013BD, 135 × 160 × 65 mm** — Place le berceau radar verticalement contre une paroi latérale. Vérifie la détection dans la zone visée, avec le couvercle fermé.
- **Batterie d’environ 110 × 85 × 25 mm** — Le support vissé est un prototype prévu pour deux bossages centraux. Une sangle de 15 mm retient la batterie. Utilise le gabarit pour vérifier l’entraxe et la visserie, puis contrôle le passage du câble et le dégagement au niveau du radar et du couvercle. [Guide du support de batterie](support-batterie/README.md) · [Câblage du module extérieur](../ALIMENTATION.md#module-radar-ext%C3%A9rieur-sur-batterie)

## Galerie 3D

Clique sur un rendu pour le voir en grand.

### Module audio

| Enceinte fermée | Tiroir vu de dessus |
| --- | --- |
| [![Boîtier fermé vu de trois quarts, grille en façade](galerie/boitier-audio-face.webp)](galerie/boitier-audio-face.webp) | [![Tiroir sorti vu de dessus, avec la plaque et les cartes](galerie/tiroir-dessus.webp)](galerie/tiroir-dessus.webp) |
| La grille protège le haut-parleur en façade. | La protoboard et ses modules restent accessibles une fois le tiroir sorti. |

[![Gros plan du panneau arrière, avec le perçage rond et quatre encoches aux angles](galerie/facade-arriere.webp)](galerie/facade-arriere.webp)

*Façade arrière. Le perçage Ø11 mm et les quatre encoches de fixation sont visibles sur ce plan.*

### Module radar · berceau vissé

| Support seul | Implantation indicative dans la boîte |
| --- | --- |
| [![Berceau avec les deux lumières de fixation au centre](support-batterie/Support_batterie.png)](support-batterie/Support_batterie.png) | [![Batterie sanglée dans la boîte Diall avec le radar sur le côté](support-batterie/Batterie_dans_boite.png)](support-batterie/Batterie_dans_boite.png) |

[Voir les bossages à contrôler](support-batterie/Bossages_Diall_reperes.jpg) · [Ouvrir le modèle Blender du support](support-batterie/Support_batterie_Diall_3013BD.blend)

## Préparer l’impression

Importe les STL en millimètres, à 100 %. Pour la Bambu Lab A1, le profil de départ est buse 0,4 mm, couche de 0,20 mm et quatre parois. Vérifie l’aperçu tranche par tranche avant de lancer.

| Pièce | Orientation de départ | État publié |
| --- | --- | --- |
| Tiroir audio | Semelle à plat sur le plateau | Tranchage réalisé dans Bambu Studio en PLA noir. Vérifier la révision de tes pièces avant montage. |
| Gabarit et berceau batterie | Semelle à plat. Commencer par le gabarit. | STL contrôlés. Tranchage et ajustement à vérifier sur la boîte. |
| Grille du haut-parleur | Face ajourée à plat | Contrôler que les ajours restent ouverts dans l’aperçu du trancheur. |
| Coque audio | Examiner d’abord l’orientation ouverture vers le haut et les zones en surplomb | Vérifier les supports et l’aspect en fonction du sens retenu. |
| Berceau radar | Poser la grande face plane sur le plateau | Le projet réemploie le berceau existant. Vérifier l’ajustement si tu réimprimes ce STL. |

[Essais mécaniques et électriques à consigner](../ESSAIS.md)

Le [support de l’ancien ESP32 extérieur](https://github.com/pasleopbelluye/systeme-anti-intrusion-canine/blob/v0.2.0/fabrication/revision-120x80/Support_ESP32_Diall.stl) se trouve dans la version ESP-NOW.
