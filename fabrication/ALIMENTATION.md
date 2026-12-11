# Alimenter les deux boîtiers

[Fabrication](README.md) · [Configuration du radar](../firmware/README.md#configurer-le-radar-ble) · [Mesures à relever](ESSAIS.md#mesures-%C3%A0-transmettre)

## Module radar extérieur sur batterie

Le LD2410C reçoit son alimentation 5 V de la batterie. Ses mesures passent directement en BLE vers l’ESP32 intérieur. En BLE, le radar et le boîtier audio ont chacun leur alimentation et leur masse locale.

```text
Batterie USB 5 V régulée
   +5 V via adaptateur USB à bornes ─────► VCC du HLK-LD2410C
   GND ─────────────────────────────────► GND du HLK-LD2410C

HLK-LD2410C  ── mesures BLE ──►  ESP32 dans le boîtier audio
```

Le fabricant du radar demande une alimentation pouvant fournir plus de **200 mA** au module. Choisis une sortie USB fixe **5 V** qui reste active sous la charge réelle du radar seul. Certains blocs se coupent à faible charge. Vérifie la polarité avant de brancher et mesure aux bornes du radar après branchement. Vérifie la continuité d’alimentation en zone libre et pendant les essais BLE. [Fiche technique Hi-Link](https://atta.szlcsc.com/upload/public/pdf/source/20240914/B05FAB673DEA8E2DA4942DF421E9CC23.pdf#page=8)

La référence, la capacité et la fiche de la batterie réellement utilisée restent à relever. La CAO représente un bloc d’environ **110 × 85 × 25 mm**. Contrôle son encombrement avec la fiche branchée et charge la batterie séparément selon les consignes du fabricant. [Berceau et gabarit](revision-120x80/support-batterie/README.md)

## Module audio intérieur

Le câblage de référence utilise un bloc fermé **12 V CC / 3 A** pour alimenter l’amplificateur et l’entrée du LM2596S. Vérifie la tension et la polarité indiquées sur ton bloc avant de reprendre ce schéma. Avec les cartes débranchées, règle ou contrôle la sortie du LM2596S à 5 V. Raccorde ensuite le DFPlayer et l’entrée 5 V/VIN de l’ESP32 si la révision de ta carte accepte bien 5 V sur cette broche. Pour programmer l’ESP32 par USB, débranche son autre alimentation 5 V. Les masses basse tension du module audio sont communes.

## Passage arrière du tiroir

Le passage **Ø11 mm** était prévu pour le câble ou l’embase d’alimentation du radar en version filaire. En BLE, le radar est alimenté dans la boîte Diall. Relève le trajet de l’alimentation intérieure sur la coque et vérifie que le tiroir coulisse sans pincer la fiche ni les fils. Pour le secours UART, voir le [câblage et la masse commune](README.md#secours-uart).
