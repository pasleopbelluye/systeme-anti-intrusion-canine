# Alimenter les deux boîtiers

[Guide de fabrication](README.md) · [Programmer les ESP32](../firmware/README.md) · [Essais à faire](ESSAIS.md)

## Module radar extérieur sur batterie

Le montage de référence proposé utilise une **batterie externe USB avec sortie fixe 5 V CC**, capable de fournir au moins 1 A en continu et de rester allumée avec le radar et l’ESP32 alimentés sans présence détectée. Le support a été dessiné pour un bloc d’environ **110 × 85 × 25 mm**. La marque, le modèle, la capacité et le connecteur de la batterie réellement utilisée restent à relever sur son étiquette. Vérifie aussi la place prise par la fiche branchée.

```text
Batterie USB 5 V fixe
   │
   ├── +5 V via adaptateur USB à bornes ─┬── VCC 5 V du radar LD2410C
   │                                    └── Entrée 5 V/VIN du DevKit V1
   └── GND ────────────────────────────┬── GND du radar
                                        └── GND de l’ESP32 extérieur

Radar OUT (logique 3,3 V) ────────────────── GPIO27 de l’ESP32 extérieur
ESP32 extérieur ── ESP-NOW ──► ESP32 intérieur
```

- **Sortie batterie.** Prends un adaptateur USB à bornes prévu pour sortir du 5 V, par exemple depuis une sortie USB-A 5 V. Vérifie les bornes au multimètre. Les couleurs de fils ne suffisent pas à identifier la polarité. Aucune cellule nue ni sortie 9, 12 ou 19 V ne se branche sur ce schéma.
- **Entrée de l’ESP32.** Sur le DevKit V1, vérifie avec la sérigraphie et la fiche de ta révision que la broche 5 V/VIN est bien une entrée pour 5 V régulés. La broche 3V3 est réservée au rail 3,3 V. Débranche la batterie avant de connecter l’USB de programmation.
- **Premier allumage.** Avec les cartes débranchées, mesure le 5 V et confirme la polarité. Raccorde ensuite le radar et l’ESP32 hors tension. Mesure à nouveau le 5 V au radar et à l’ESP32 pendant l’émission radio, puis vérifie que la batterie ne se coupe pas en l’absence de mouvement. Charge la batterie séparément en suivant les consignes du fabricant.

Le radar LD2410C est prévu pour 5 V. Son fabricant demande une source capable de fournir plus de 200 mA pour le radar seul. Le seuil de 1 A ci-dessus est une marge de dimensionnement pour le module entier. [Fiche technique Hi-Link](https://atta.szlcsc.com/upload/public/pdf/source/20240914/B05FAB673DEA8E2DA4942DF421E9CC23.pdf#page=8)

## Module audio intérieur sur secteur basse tension

Le guide de référence utilise un bloc fermé **12 V CC / 3 A**. Le bloc alimente l’ampli et l’entrée du LM2596S. Règle la sortie du LM2596S à 5 V, cartes débranchées, puis raccorde le DFPlayer et l’ESP32 intérieur. Mesure l’alimentation réelle si tu reprends un autre bloc. Les deux boîtiers radio sont alimentés séparément. Chacun a sa masse locale commune à ses propres cartes.

## Passage arrière du tiroir

Le perçage arrière du tiroir était prévu pour le câble ou l’embase d’alimentation du radar **dans la variante filaire**. Vérifie le diamètre de la pièce choisie avant de la monter. Avec le radar extérieur alimenté par batterie, ce passage ne joue aucun rôle dans la liaison entre boîtiers. L’arrivée 12 V du module audio garde son propre chemin de câblage, à vérifier sur la coque et le connecteur employés.
