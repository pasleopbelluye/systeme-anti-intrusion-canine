# Programmer le S.A.I.C.

| Programme | Carte | Rôle |
| --- | --- | --- |
| [SAIC_Etabli.ino](SAIC_Etabli/SAIC_Etabli.ino) | ESP32 unique | Vérifie la chaîne filaire et la lecture MP3 |
| [SAIC_Radar.ino](SAIC_Radar/SAIC_Radar.ino) | ESP32 extérieur | Lit la sortie OUT du radar sur GPIO27 et transmet son état |
| [SAIC_Audio.ino](SAIC_Audio/SAIC_Audio.ino) | ESP32 intérieur | Reçoit l’état et commande la lecture si l’interrupteur est armé |

## Préparer Arduino IDE

1. Installe [Arduino IDE 2](https://www.arduino.cc/en/software/) et ouvre **Fichier → Préférences** sous Windows ou Linux, ou **Arduino IDE → Settings** sous macOS.
2. Dans **URL de gestionnaire de cartes supplémentaires** (*Additional Boards Manager URLs*), clique sur le bouton à droite du champ. Ajoute cette adresse sur une nouvelle ligne en conservant les adresses déjà saisies, puis valide la liste et les préférences.

   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```

3. Ouvre **Outils → Type de carte → Gestionnaire de cartes** ou utilise l’icône des cartes dans la barre latérale. Recherche `esp32`, sélectionne **esp32 par Espressif Systems** et installe **3.3.8**, la version utilisée pour la compilation du S.A.I.C.
4. Dans le **Gestionnaire de bibliothèques**, installe **DFRobotDFPlayerMini 1.0.6**. Télécharge [le dépôt en ZIP](https://github.com/pasleopbelluye/systeme-anti-intrusion-canine/archive/refs/heads/main.zip) et extrais-le. Copie le dossier `firmware/libraries/SAICCommun` dans le dossier `libraries` du carnet de croquis indiqué dans les préférences Arduino IDE. Crée ce dossier au besoin et relance l’IDE.
5. Ouvre le fichier `.ino` dans son dossier. Branche une carte avec un **câble USB de données**, sélectionne **DOIT ESP32 DEVKIT V1**, puis son port dans le sélecteur de cartes ou dans **Outils → Port**. Si tu as un doute, débranche puis rebranche la carte pour repérer le port qui apparaît. Clique sur **Vérifier**, puis **Téléverser**.
6. Prépare [la microSD et ses deux pistes](../fabrication/audio/README.md), puis commence par le [test filaire](../fabrication/README.md#c%C3%A2blage). Ouvre le moniteur série à **115200 bauds**. Si tu as manqué le message de démarrage, redémarre la carte avec son bouton **EN** ou **RESET**.

[Installation Arduino-ESP32 par Espressif](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html#installing-using-arduino-ide) · [Sélectionner la carte et le port dans Arduino IDE](https://support.arduino.cc/hc/en-us/articles/4406856349970-Select-board-and-port-in-Arduino-IDE)

## Appairer les deux cartes

1. Carte par carte, téléverse `SAIC_Radar` et `SAIC_Audio` par USB, sans autre alimentation. Ouvre le moniteur série et relève la ligne `MAC station` au redémarrage. Cette première compilation permet de récupérer les adresses.
2. Dans le dossier `firmware`, lance la commande ci-dessous avec Python 3. Remplace les deux adresses d’exemple par les adresses affichées. Le script crée deux fichiers `radio_privee.h` avec des clés aléatoires. Sous Windows, si `python3` est introuvable, essaie la même commande avec `py -3`. Garde les fichiers générés sur ton ordinateur.

   ```text
   python3 configurer_radio.py --radar 02:00:00:00:00:01 --audio 02:00:00:00:00:02
   ```

3. Téléverse à nouveau les deux programmes. Les deux cartes utilisent le canal 6 et une liaison directe ESP-NOW chiffrée, sans routeur. Pour refaire l’appairage ou choisir un autre canal, relance le script avec `--renouveler`, éventuellement `--canal`, puis reprogramme les deux cartes.
4. Sur table et interrupteur ouvert, vérifie que le récepteur affiche d’abord `DFPlayer pret`, puis `Liaison radio etablie`. Attends `Zone libre`, ferme l’interrupteur sur GPIO26 et approche. Suis ensuite la [checklist des essais sur table](../fabrication/ESSAIS.md#essai-sur-table) et, en cas de panne, le [diagnostic en trois étapes](../fabrication/README.md#d%C3%A9pannage).

Le radar transmet chaque changement et renvoie son état environ toutes les 400 ms. La carte audio ne lance qu’une piste par nouvelle présence détectée quand elle est armée. Une zone déjà occupée au rétablissement du lien doit d’abord se libérer. Le désarmement coupe la lecture. Au bout d’environ 1,8 s sans état valide, le récepteur signale la perte de liaison et arrête la piste.

Pour vérifier les versions en ligne de commande avec Arduino CLI, depuis `firmware` après installation du paquet ESP32 et de la bibliothèque DFPlayer :

```sh
arduino-cli compile --fqbn esp32:esp32:esp32doit-devkit-v1 --libraries libraries SAIC_Etabli
arduino-cli compile --fqbn esp32:esp32:esp32doit-devkit-v1 --libraries libraries SAIC_Radar
arduino-cli compile --fqbn esp32:esp32:esp32doit-devkit-v1 --libraries libraries SAIC_Audio
```

Les résultats de compilation et les [essais sur le montage physique](../fabrication/ESSAIS.md) sont documentés séparément. [Référence ESP-NOW d’Espressif](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/network/esp_now.html)
