# Fabriquer et réparer le S.A.I.C.

[Accueil](../README.md) · [🔧 Matériel](#matériel) · [🔌 Câblage](#câblage) · [📐 Boîtier 3D](#boîtier-3d) · [🏷️ Étiquette](#étiquette-du-boîtier) · [✅ Essais](ESSAIS.md) · [🧰 Dépannage](#dépannage)

Le radar est alimenté sur batterie dehors. L’ESP32 dans le boîtier audio reçoit ses mesures en Bluetooth Low Energy et décide quand lancer une scène. Blynk permet de commander et de surveiller l’appareil par Wi-Fi quand il est configuré.

![Le tiroir audio et le module radar sur batterie](revision-120x80/apercu-deux-modules.jpg)

## Matériel

| Qté | Pièce |
| --- | --- |
| 1 + 1 | Radar BLE **HLK-LD2410C** avec connecteur et **ESP32 DevKit V1** ESP-WROOM-32 à 30 broches |
| 1 + 1 | **DFPlayer Mini HW-247A** et microSD FAT32 ≤ 32 Go |
| 1 + 1 | Amplificateur mono **HW-327 / TPA3118D2** et **Dayton Audio PC105-4** (4 Ω) |
| 1 + 1 | Bloc secteur fermé de référence **12 V CC / 3 A** et convertisseur **LM2596S** 5 V |
| 1 + 1 | Batterie extérieure USB 5 V et adaptateur USB à bornes. [Choisir et câbler la batterie](ALIMENTATION.md) |
| 1 + 1 | **Diall 3013BD 160 × 135 × 65 mm** et protoboard 120 × 80 mm |
| 1 de chaque | Coque, tiroir, grille, berceau radar et support batterie. [STL et gabarit](revision-120x80/README.md#fichiers-3d) |
| 1 + 2 | Sangle auto-agrippante 15 mm et vis avec rondelles pour les deux bossages. Dimensions à relever avec le gabarit. |
| 4 + 4 | Vis nylon M2,5 courtes et rondelles isolantes Ø9 mm pour la protoboard |
| Selon le montage | Résistance 1 kΩ pour l’entrée RX du DFPlayer, câbles, connecteurs, fixations M3 et joint du haut-parleur |

**Outillage** · Multimètre, tournevis, pied à coulisse, câble USB de données et imprimante 3D.

## Câblage

![Frise du signal, du radar BLE jusqu’au haut-parleur](visuels/chaine-sur-etabli.webp)

Effectue le câblage hors tension. Vérifie le 5 V aux modules avant de lancer les essais. [Alimentation et polarités](ALIMENTATION.md)

| Départ | Arrivée |
| --- | --- |
| Batterie 5 V et son GND | VCC et GND du radar extérieur |
| Radar LD2410C | Mesures BLE vers l’ESP32 intérieur |
| Bloc 12 V CC | Entrée de l’ampli et entrée du LM2596S |
| Sortie 5 V du LM2596S | VCC du DFPlayer et entrée 5 V/VIN de l’ESP32 hors USB, si compatible |
| TX du DFPlayer | **GPIO32** de l’ESP32 (RX de Serial2) |
| **GPIO33** de l’ESP32 (TX de Serial2) | RX du DFPlayer, via la résistance de **1 kΩ** |
| DAC_L et GND du DFPlayer | Entrée analogique de l’ampli et masse signal |
| OUT+ et OUT− de l’ampli | Deux bornes du haut-parleur. Les deux fils restent isolés de la masse. |

Le **GPIO25** sert au diagnostic DAC `t`. Pour l’écouter, utiliser une entrée audio adaptée au signal du DAC. Le haut-parleur de 4 Ω reste raccordé à l’amplificateur. Le moniteur série permet d’armer avec `a` et de désarmer avec `x` sans Blynk. L’état est mémorisé par le firmware.

### Secours UART

Pour un essai filaire de proximité, relie **TX du radar → GPIO27/RX** et **RX du radar ← GPIO26/TX**, avec une masse commune et une logique 3,3 V. Serial1 fonctionne à **256 000 bauds**. Garde une seule alimentation 5 V par carte. Les mesures BLE ont la priorité lorsqu’elles sont récentes. Le firmware peut lire les trames UART quand la liaison BLE manque et que le câble est raccordé.

### Premier démarrage

1. Prépare [la microSD FAT32 et ses quinze pistes](audio/README.md).
2. Installe et configure [le programme ChienBlynk](../firmware/README.md). Pour le premier test BLE, laisse le secours UART débranché.
3. Vérifie une lecture manuelle à faible volume avec `1` au moniteur série, puis utilise `d` pour identifier les mesures BLE. Arme avec `a`, attends une zone libre, réalise une approche et vérifie le déclenchement dans la [checklist](ESSAIS.md#essai-sur-table).

### Régler le radar

Repère le nom du module dans **HLKRadarTools**. Relève les réglages existants et ferme l’application avant de connecter l’ESP32. Le firmware filtre ensuite les mesures selon le rayon et les seuils de cibles mobiles ou immobiles. Commence avec les valeurs du programme, réalise des passages dans et hors zone et ajuste via les paramètres Blynk. [Configuration du radar](../firmware/README.md#configurer-le-radar-ble)

## Boîtier 3D

Le tiroir reçoit la protoboard **120 × 80 mm** et ses modules audio. La Diall extérieure reçoit le radar vertical et la batterie fixée par une sangle.

![Animation du tiroir audio coulissant](revision-120x80/galerie/tiroir-coulissant.gif)

[Modèles et montage](revision-120x80/README.md) · [Fixer ou retirer la batterie](revision-120x80/support-batterie/README.md)

## Étiquette du boîtier

![Étiquette S.A.I.C. avec le logo du projet et le QR code du dépôt GitHub](visuels/etiquette-saic.png)

[**Télécharger l’étiquette (PDF A4)**](https://github.com/pasleopbelluye/systeme-anti-intrusion-canine/raw/refs/heads/main/fabrication/visuels/etiquette-saic-a4.pdf)

Imprime le PDF sur une feuille **A4 en taille réelle (100 %)**. Désactive l’option « Ajuster à la page », puis découpe l’étiquette **90 × 45 mm** en suivant les repères et colle-la sur le boîtier.

## Dépannage

![Batterie dans son support et radar sur la paroi de la Diall](revision-120x80/support-batterie/Batterie_dans_boite.png)

| Symptôme | Vérification |
| --- | --- |
| Aucun radar BLE trouvé | Mesure le 5 V au radar, vérifie le nom complet et le mot de passe dans le fichier local, puis ferme l’application du téléphone. Rapproche le radar et l’ESP32 et tape `d`. |
| Radar connecté, cible filtrée | Avec `d`, relève la distance, le type de cible et son énergie. Vérifie le rayon et les seuils. Essaie la même approche couvercle ouvert puis fermé. |
| Présence confirmée, aucun son | Vérifie l’état d’armement avec `a`, puis essaie la piste `1` à faible volume. Vérifie le message DFPlayer, les fils RX/TX, la présence de 15 pistes et le chemin `mp3/0004.mp3` à `mp3/0015.mp3`. |
| Le son grésille ou l’ESP32 redémarre | Réduis le volume et mesure les rails 12 V et 5 V pendant la lecture. Vérifie masses et connecteurs. |
| Blynk reste hors ligne | Vérifie la configuration locale, le Wi-Fi et l’état indiqué au moniteur série. Essaie d’abord la détection et le son en local. |
| Perte de mesure | Tape `d`, rapproche les boîtiers et observe la reprise BLE. Pour tester le secours, vérifie le câblage UART et la masse commune. |

[Checklist sur table et porte fermée](ESSAIS.md)
