<div align="center">

<img src="Banniere_SAIC.png" width="360" alt="S.A.I.C. — Système anti-intrusion canine">

**Un radar détecte une approche. Derrière la porte, on entend un chien réagir.**

[🔧 Montage](fabrication/README.md) · [📡 Code et Bluetooth](firmware/README.md) · [📐 Modèles 3D](fabrication/revision-120x80/README.md) · [🧰 Dépannage](fabrication/README.md#dépannage)

</div>

![Le tiroir audio et le radar BLE sur batterie](fabrication/revision-120x80/apercu-deux-modules.jpg)

## Découvrir

Le S.A.I.C. simule la réaction d’un chien de garde derrière une porte. Le radar extérieur **HLK-LD2410C** transmet ses mesures par Bluetooth Low Energy à **l’ESP32 du boîtier audio**. Lorsque l’appareil est armé, l’ESP32 filtre les cibles par distance et énergie et lance une scène sonore sur le DFPlayer. Le Wi-Fi sert aux commandes et aux notifications Blynk quand elles sont configurées.

## Fabriquer

- **Dehors** · Le radar et sa batterie 5 V sont fixés dans une boîte Diall. [Alimentation](fabrication/ALIMENTATION.md) · [Support de batterie](fabrication/revision-120x80/support-batterie/README.md)
- **Dedans** · La protoboard 120 × 80 mm, l’ESP32 et la chaîne audio prennent place sur un tiroir coulissant. [Brochage et montage](fabrication/README.md#câblage) · [Pistes audio de test](fabrication/audio/README.md)

![Le tiroir coulissant donne accès à la protoboard](fabrication/revision-120x80/galerie/tiroir-coulissant.gif)

[Modèles Blender et galerie](fabrication/revision-120x80/README.md#galerie-3d) · [ZIP des STL v0.3.0](https://github.com/pasleopbelluye/systeme-anti-intrusion-canine/releases/download/v0.3.0/SAIC-STL-v0.3.0.zip)

## Vérifier et dépanner

Commence par tester le son et les mesures BLE sur table. Recommence porte fermée et note la portée, le délai de déclenchement et les faux déclenchements. Le secours UART se teste séparément avec un câble. [Checklist et mesures](fabrication/ESSAIS.md) · [Trouver une panne](fabrication/README.md#dépannage)

La [révision BLE v0.3.1](https://github.com/pasleopbelluye/systeme-anti-intrusion-canine/releases/tag/v0.3.1) ajoute l’armement et le désarmement par le moniteur série, sans Blynk. L’ancienne version à deux ESP32 reste disponible sous [v0.2.0 ESP-NOW](https://github.com/pasleopbelluye/systeme-anti-intrusion-canine/releases/tag/v0.2.0).

[Licences et crédits](LICENCES.md)
