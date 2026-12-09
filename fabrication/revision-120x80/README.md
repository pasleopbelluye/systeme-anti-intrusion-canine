# Révision mécanique S.A.I.C. 120 × 80 mm

[Accueil](../../README.md) · [Câblage](../README.md#câblage) · [Pièces 3D](#fichiers-3d) · [Dépannage](../README.md#dépannage)

**Deux modules**. La coque intérieure reçoit un tiroir équipé d’une plaque de prototypage de 120 × 80 mm. La boîte extérieure abrite le radar vertical, l’ESP32 émetteur et la batterie.

## Fichiers 3D

| Fichier | Usage |
| --- | --- |
| [Assemblage Blender](SAIC_Protoboard_120x80_Radar_Diall.blend) | Deux scènes modifiables, audio et radar, à l’échelle millimétrique |
| [Tiroir 120 × 80 mm](Tiroir_120x80_D11.stl) | Pièce à imprimer pour monter la protoboard dans la coque audio |
| [Support ESP32 Diall](Support_ESP32_Diall.stl) | Pièce à imprimer pour le DevKit V1 extérieur |
| [Berceau radar ChatGPT](Berceau_Radar_ChatGPT.stl) | Réutiliser la pièce existante ou imprimer ce STL pour une nouvelle installation |
| [Coque Claude](../Corps_Principal.stl) et [grille du haut-parleur](../Grille_HP.stl) | À reprendre pour fabriquer l’enceinte audio |

## Monter le tiroir audio

![Tiroir coulissant ouvert montrant la protoboard et ses modules](01_Tiroir_120x80.png)

1. Place l’ESP32, le lecteur microSD, l’amplificateur et le convertisseur sur la plaque. La CAO représente une plaque de 1,6 mm et laisse 8,5 mm sous la carte. Vérifie la hauteur des soudures et du faisceau de ton montage.
2. Maintiens les bords avec quatre vis nylon M2,5 courtes et des rondelles isolantes Ø9 mm. Le passage d’alimentation du radar utilise le perçage fermé **Ø11 mm**. Les quatre encoches ouvertes reprennent les vis M3 du boîtier Claude.
3. Fais coulisser le tiroir à la main avec le faisceau en place. Vérifie le rayon de courbure des fils et l’accès à l’USB et à la microSD en sortant le tiroir.

## Monter le radar extérieur

![Boîte Diall ouverte montrant le berceau radar vertical, le support ESP32 et la batterie](02_Radar_Diall.png)

- **Boîte Diall 3013BD, 135 × 160 × 65 mm** — Place le berceau ChatGPT verticalement contre une paroi latérale. Vérifie la détection dans la zone visée, avec le couvercle fermé.
- **ESP32 DevKit V1 à 30 broches** — Fixe la carte sur les entretoises, aux entraxes de **46,4 × 23,1 mm**. La semelle plane se pose sur des cales adhésives ajustées aux bossages réels de la boîte.
- **Batterie d’environ 110 × 85 × 25 mm** — Vérifie la place de son connecteur et du faisceau. L’implantation intérieure des cales et des bossages est estimée en CAO.

## Préparer l’impression

Importer les STL en millimètres à **100 %**, semelle à plat. Le tranchage a été vérifié sur un profil **Bambu Lab A1, buse de 0,4 mm, PLA noir, couches de 0,20 mm et quatre parois**. Les dimensions et le montage final restent à contrôler sur les pièces imprimées et le matériel réel.
