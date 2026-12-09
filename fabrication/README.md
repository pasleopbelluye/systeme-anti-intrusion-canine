# Fabriquer et réparer le S.A.I.C.

[Retour à la présentation](../README.md) · [Matériel](#matériel) · [Câblage](#câblage) · [Boîtier 3D](#boîtier-3d) · [Vérifications](#vérifications) · [Dépannage](#dépannage)

Commence sur l’établi avec **un ESP32 et deux pistes audio**. Une fois la chaîne vérifiée, consulte le montage à deux modules pour placer la détection et la diffusion de part et d’autre de la porte. [Guide mécanique de la révision 120 × 80 mm](revision-120x80/README.md)

## Matériel

| Pièce | Référence du montage |
| --- | --- |
| Détection | Radar de présence Hi-Link **HLK-LD2410C**, avec son connecteur |
| Commande | **ESP32 DevKit V1** à 30 broches, module ESP-WROOM-32 |
| Lecture | **DFPlayer Mini** HW-247A et carte microSD FAT32 ≤ 32 Go |
| Diffusion | Ampli mono **HW-327 / TPA3118D2** et **Dayton Audio PC105-4** (4 Ω) |
| Alimentation | Bloc secteur fermé **12 V CC / 3 A** pour ce montage de référence, convertisseur **LM2596S** réglé à 5 V |
| Petites pièces | Interrupteur, résistance de 1 kΩ, fils, visserie, joint pour le haut-parleur et multimètre |

## Câblage

Broches de l’ESP32 **DevKit V1** pour l’exemple ci-dessous. Repère les signaux sur la sérigraphie de ton module. Câble hors tension, puis mesure la sortie du convertisseur à **5 V** avant d’y raccorder le radar et le lecteur. Les masses basse tension du montage sont communes. Utilise une seule source 5 V pour l’ESP32 et débranche son alimentation externe pour le programmer par USB.

| Départ | Arrivée |
| --- | --- |
| Bloc 12 V CC | Entrée de l’ampli et entrée du LM2596S, en respectant les polarités |
| Sortie 5 V du LM2596S | VCC du radar, VCC du DFPlayer et entrée 5 V/VIN de l’ESP32 si alimenté hors USB |
| **OUT** du radar, niveau logique 3,3 V | **GPIO27** de l’ESP32 |
| **GPIO17** de l’ESP32 (TX) | **RX** du DFPlayer, via la résistance de **1 kΩ** |
| **TX** du DFPlayer | **GPIO16** de l’ESP32 (RX) |
| **GPIO26** de l’ESP32 | Interrupteur vers GND. Fermé pour armer, ouvert pour désarmer. |
| **DAC_L** et GND du DFPlayer | Entrée analogique de l’ampli mono et masse signal |
| Sorties **OUT+** et **OUT−** de l’ampli | Deux bornes du haut-parleur. Les deux fils restent isolés de la masse. |

Le 12 V ci-dessus est un choix de montage. Si tu reprends un appareil existant, lis l’étiquette de son bloc et vérifie la tension de chaque carte avant de remplacer une pièce. [Hi-Link LD2410C](https://www.hlktech.net/index.php?id=65) · [Brochage et série du DFPlayer](https://wiki.dfrobot.com/dfr0299/docs/20905) · [Fiche du TPA3118D2](https://www.ti.com/lit/ds/symlink/tpa3118d2.pdf)

### Sons et premier démarrage

1. Place deux MP3 courts dans `mp3/0001.mp3` et `mp3/0002.mp3` à la racine d’une carte FAT32. Utilise des prises que tu as enregistrées ou des sons dont la licence permet ton usage.
2. Dans Arduino IDE, installe le paquet de cartes **esp32** d’Espressif et la bibliothèque **DFRobotDFPlayerMini**. Sélectionne **DOIT ESP32 DEVKIT V1**, puis téléverse le programme ci-dessous.
3. Démarre interrupteur ouvert et ouvre le moniteur série à **115200 bauds**. Une fois le lecteur prêt, arme l’appareil à faible volume et entre dans la zone. Le montage joue une piste par présence et alterne les deux fichiers. Ouvre l’interrupteur pour arrêter la lecture.

<details>
<summary><strong>Voir le programme Arduino de démarrage</strong></summary>

Cet exemple est conçu pour valider la chaîne sur un seul ESP32. Il reste à essayer sur ton matériel.

```cpp
#include <Arduino.h>
#include <DFRobotDFPlayerMini.h>

constexpr int radarPin = 27;
constexpr int armPin = 26;
constexpr int playerRx = 16;
constexpr int playerTx = 17;
constexpr unsigned long settleMs = 200;

DFRobotDFPlayerMini player;
bool playerReady = false;
bool lastRawPresence = false;
bool presence = false;
bool playedDuringPresence = false;
bool wasArmed = false;
unsigned long rawChangedAt = 0;
int nextTrack = 1;

void setup() {
  pinMode(radarPin, INPUT_PULLDOWN);
  pinMode(armPin, INPUT_PULLUP);
  Serial.begin(115200);
  Serial1.begin(9600, SERIAL_8N1, playerRx, playerTx);
  delay(1000);
  playerReady = player.begin(Serial1);
  if (playerReady) {
    player.volume(8);
    Serial.println("DFPlayer pret");
  } else {
    Serial.println("DFPlayer absent : verifier alimentation, carte SD et RX/TX");
  }
}

void loop() {
  const unsigned long now = millis();
  const bool rawPresence = digitalRead(radarPin) == HIGH;
  if (rawPresence != lastRawPresence) {
    lastRawPresence = rawPresence;
    rawChangedAt = now;
  }
  if (now - rawChangedAt >= settleMs && rawPresence != presence) {
    presence = rawPresence;
    Serial.println(presence ? "Presence" : "Zone libre");
  }
  if (!presence) {
    playedDuringPresence = false;
  }

  const bool armed = digitalRead(armPin) == LOW;
  if (playerReady && wasArmed && !armed) {
    player.stop();
  }
  if (playerReady && armed && presence && !playedDuringPresence) {
    player.playMp3Folder(nextTrack);
    nextTrack = (nextTrack == 1) ? 2 : 1;
    playedDuringPresence = true;
  }
  wasArmed = armed;
  delay(20);
}
```

</details>

[Bibliothèque Arduino du lecteur](https://github.com/DFRobot/DFRobotDFPlayerMini) · [Série sur ESP32](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/serial.html)

## Boîtier 3D

La révision actuelle utilise un **tiroir audio pour protoboard 120 × 80 mm** et une **boîte Diall pour le radar**. [Voir les modèles, les STL et le montage](revision-120x80/README.md)

### Version intégrée antérieure

**Modèle Claude** · Un caisson acoustique en bas, un tiroir électronique démontable en haut et un berceau radar derrière la façade. Le modèle permet de changer une carte sans réimprimer le corps.

![Vue éclatée montrant le tiroir électronique, le berceau du radar, le corps et la grille](02_vue_eclatee.png)

| Fichier | Utilisation |
| --- | --- |
| [SAIC_Boitier.blend](SAIC_Boitier.blend) | Source modifiable dans Blender, en millimètres |
| [Corps principal](Corps_Principal.stl) | Chambre du haut-parleur et logement du tiroir |
| [Couvercle arrière](Couvercle_Arriere.stl) | Plateau pour monter les cartes hors du boîtier |
| [Berceau du radar](Berceau_Radar.stl) | Support du LD2410C derrière la fenêtre avant |
| [Grille du haut-parleur](Grille_HP.stl) | Protection amovible en façade |

1. Importe les STL en millimètres, à 100 %. Vérifie les cotes des cartes et les passages de câbles sur le plateau électronique avant d’imprimer le grand corps.
2. Pose le Dayton en façade avec son joint. Amène ses deux fils au tiroir sans les faire frotter contre la membrane. Garde la ventilation des cartes dégagée.
3. Oriente la face antennes du radar vers la fenêtre plastique, sans pièce métallique devant elle. Fixe les cartes au tiroir, branche le haut-parleur puis glisse le tiroir et ferme avec ses quatre vis M3.

[Vue avant](01_ensemble.png) · [Vue arrière](01b_ensemble_arriere.png) · [Coupe longitudinale](03_coupe_longitudinale_x0.png) · [Coupe du plateau électronique](04_coupe_plateau_electronique.png)

### Liaison entre les deux modules

Le module extérieur regroupe le LD2410C, un ESP32 et la batterie. Le module intérieur regroupe le second ESP32 et la chaîne audio. Le programme plus haut couvre l’essai filaire avec une seule carte. Pour la variante radio, valider l’envoi et la réception sur le même canal ESP-NOW, d’abord sur l’établi puis aux emplacements réels, porte fermée. [Montage extérieur Diall](revision-120x80/README.md#monter-le-radar-extérieur) · [Exemples ESP-NOW d’Espressif](https://docs.espressif.com/projects/arduino-esp32/en/latest/libraries/espnow.html)

## Vérifications

| Essai | Résultat attendu |
| --- | --- |
| Approcher dans la zone, appareil armé | Une piste démarre. Rester devant le radar ne relance pas le son. |
| Quitter la zone, puis revenir | La piste suivante démarre. |
| Désarmer pendant la lecture | La lecture s’arrête. Une nouvelle approche ne déclenche aucun son. |
| Passer hors de la zone à surveiller | Le dispositif reste silencieux après réglage et orientation du radar. |
| Écouter depuis l’extérieur, porte fermée | Les sons sont audibles et intelligibles, sans saturation gênante. |

Répète les essais après avoir fermé le boîtier. Note la distance, le délai de réponse et les déclenchements hors zone pour comparer tes réglages.

## Dépannage

| Symptôme | Vérification à faire en premier |
| --- | --- |
| Aucune réaction du radar | Mesure le 5 V et vérifie dans le moniteur série que l’état change à l’approche et au départ. Teste le radar à découvert, puis derrière sa fenêtre plastique. |
| Le radar réagit, mais aucun son | Vérifie que le lecteur est détecté au démarrage. Contrôle les broches RX/TX, la masse commune, le volume, le dossier `mp3` et les deux noms de fichiers. Puis vérifie le signal entre la sortie DAC et l’ampli. |
| Le son grésille ou l’ESP32 redémarre | Réduis le volume. Mesure les rails 12 V et 5 V pendant la lecture. Éloigne les fils de signal des fils du haut-parleur et vérifie les masses et prises. |
| Le système déclenche en permanence | Observe l’état « Zone libre ». Oriente le radar hors du trottoir et diminue la portée par zone avec HLK Radar Tool. Compare capot monté et démonté. |
| Une carte doit être remplacée | Coupe l’alimentation, photographie les branchements, retire le tiroir et remplace un module à la fois. Refais les vérifications sur l’établi avant de refermer. |
