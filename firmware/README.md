# Programmer le S.A.I.C. Bluetooth

Le [croquis ChienBlynk](ChienBlynk/ChienBlynk.ino) tourne sur l’ESP32 du boîtier audio. Il lit les mesures du radar extérieur directement en Bluetooth Low Energy (BLE). Il peut aussi utiliser la liaison UART filaire quand elle est raccordée et que les mesures BLE ne sont plus récentes. Le Wi-Fi de l’ESP32 sert à Blynk. La détection et la lecture automatique peuvent fonctionner en local.

## Installer Arduino IDE

1. Installe [Arduino IDE 2](https://www.arduino.cc/en/software/). Dans **Fichier → Préférences** (Windows/Linux) ou **Arduino IDE → Settings** (macOS), ajoute cet index dans **URL de gestionnaire de cartes supplémentaires**, sur sa propre ligne, puis valide la liste et les préférences.

   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```

2. Dans **Gestionnaire de cartes**, installe **esp32 par Espressif Systems 3.3.8**. Pour le **DOIT ESP32 DevKit V1** à module **ESP-WROOM-32**, sélectionne le profil Arduino **ESP32 Dev Module**. Dans **Outils → Partition Scheme**, choisis **Huge APP (3MB No OTA/1MB SPIFFS)**. Le profil Arduino nommé DOIT limite la taille à 1,25 Mio, ce qui bloque la compilation quand Blynk est configuré. Le test DAC utilise le GPIO25 de cette puce.
3. Dans **Gestionnaire de bibliothèques**, installe **NimBLE-Arduino 2.5.2**, **MyLD2410 1.2.8**, **Blynk 1.4.0** et **DFRobotDFPlayerMini 1.0.6**.
4. Télécharge [l’archive v0.3.1](https://github.com/pasleopbelluye/systeme-anti-intrusion-canine/archive/refs/tags/v0.3.1.zip). Extrais le dossier `firmware/ChienBlynk` en gardant tous ses fichiers ensemble, dont `partitions.csv`. Le croquis utilise une carte à **4 Mo** de flash et une partition d’application de **3 Mo**. Le CSV fourni fixe le découpage de la flash. Le réglage Huge APP fixe aussi la limite de taille que vérifie Arduino IDE.
5. Avec l’alimentation externe de l’ESP32 débranchée, branche un câble USB de données. Sélectionne le port qui apparaît dans **Outils → Port** et ouvre `ChienBlynk.ino`. Lance **Vérifier**, puis **Téléverser**. Ouvre le moniteur série à **115200 bauds**.

[Guide Espressif](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html#installing-using-arduino-ide) · [Sélectionner le port dans Arduino IDE](https://support.arduino.cc/hc/en-us/articles/4406856349970-Select-board-and-port-in-Arduino-IDE)

## Configurer le radar BLE

Alimente le LD2410C en 5 V et relève son **nom BLE complet** dans HLKRadarTools sur ton téléphone. Ferme l’application après le relevé pour libérer la connexion. Copie `RadarSecrets.example.h` sous le nom `RadarSecrets.h`, renseigne `RADAR_BLE_NAME` et le mot de passe du radar s’il diffère de celui d’usine, puis téléverse le croquis. Garde ce fichier dans ta copie locale. Avec le nom vide, le Bluetooth reste désactivé et le secours UART reste disponible.

Prépare ensuite la [carte microSD de test](../fabrication/audio/README.md) et suis les [essais sur table](../fabrication/ESSAIS.md#essai-sur-table). Pour le premier essai BLE, laisse les deux lignes UART du radar débranchées. Au moniteur série, `d` doit indiquer des trames **BLE** et afficher distances et énergies des cibles mobiles et immobiles.

Le code démarre avec un rayon de **250 cm**, les seuils d’énergie **45/100** (mobile) et **60/100** (immobile), et confirme une cible au bout d’environ **400 ms** ou **2 s**, selon son état. Après environ **1,5 s** sans mesure BLE, il peut utiliser l’UART si celui-ci fournit des trames. La présence prolongée peut déclencher une nouvelle scène si la lecture est terminée et que le délai de répétition est écoulé. Une répétition réglée à zéro la désactive. Les réglages Blynk sont mémorisés par l’ESP32.

| Commande série | Action |
| --- | --- |
| `a` | Armer le déclenchement automatique |
| `x` | Désarmer et arrêter la scène automatique en cours |
| `d` | Diagnostiquer les mesures radar et le lien BLE ou UART |
| `1`, `2`, `3` | Lancer les pistes manuelles de la microSD |
| `0` | Arrêter la lecture en cours |
| `+`, `-` | Modifier le volume |
| `r` | Redémarrer le DFPlayer et relancer sa détection |
| `t` | Tester l’extrait intégré via le DAC GPIO25. Le test est distinct de la sortie du DFPlayer. |

À **115200 bauds**, l’ESP32 confirme l’état dans le moniteur série, même si tu renvoies la même commande. L’armement série et Blynk utilisent le même état. Il est enregistré après environ deux secondes sans modification des réglages et affiché au redémarrage. Pour arrêter une piste manuelle, utilise `0`.

## Activer Blynk

Crée un modèle Blynk pour un ESP32 en Wi-Fi et un appareil dérivé. Copie `BlynkSecrets.example.h` sous le nom `BlynkSecrets.h`. Renseigne ton identifiant et nom de modèle, le jeton de l’appareil et tes paramètres Wi-Fi, puis téléverse la carte. Conserve ce fichier en local. Avec les valeurs d’exemple, la connexion au cloud reste désactivée.

| Broches virtuelles | Type et usage |
| --- | --- |
| V0, V1 | Entiers. Armement 0/1 et volume 0–30. |
| V3–V6 | Entiers 0/1, boutons momentanés. Jouer les pistes 1, 2 et 3, puis arrêter. |
| V7, V8 | Entiers lus en sortie. Présence 0/1 et piste manuelle 0–3. |
| V9, V10 | Entiers. Rayon 50–600 cm et répétition 0–120 s. |
| V11, V12 | Entiers 0–100. Seuils d’énergie mobile et immobile. |
| V13, V14 | Chaînes lues en sortie. État du radar et du lecteur, puis journal d’activité. |

Crée l’événement `presence_detectee` et active les notifications si souhaité. Le firmware limite leur fréquence à une notification par tranche de 15 minutes quand il est connecté. [Datastreams Blynk](https://docs.blynk.io/en/blynk.console/templates/datastreams)

Le [firmware ESP-NOW à deux ESP32](https://github.com/pasleopbelluye/systeme-anti-intrusion-canine/tree/v0.2.0/firmware) est disponible dans la version antérieure.
