# Programmer le S.A.I.C.

| Programme | Carte | Rôle |
| --- | --- | --- |
| [SAIC_Etabli.ino](SAIC_Etabli/SAIC_Etabli.ino) | ESP32 unique | Vérifie la chaîne filaire et la lecture MP3 |
| [SAIC_Radar.ino](SAIC_Radar/SAIC_Radar.ino) | ESP32 extérieur | Lit la sortie OUT du radar sur GPIO27 et transmet son état |
| [SAIC_Audio.ino](SAIC_Audio/SAIC_Audio.ino) | ESP32 intérieur | Reçoit l’état et commande la lecture si l’interrupteur est armé |

## Préparer Arduino IDE

1. Télécharge [le dépôt en ZIP](https://github.com/pasleopbelluye/systeme-anti-intrusion-canine/archive/refs/heads/main.zip) et extrais-le. Garde chaque fichier `.ino` dans son dossier.
2. Installe le paquet **esp32 par Espressif Systems 3.3.8** et sélectionne **DOIT ESP32 DEVKIT V1**. Dans le gestionnaire de bibliothèques, installe **DFRobotDFPlayerMini 1.0.6**.
3. Copie le dossier `firmware/libraries/SAICCommun` dans le dossier `libraries` du carnet de croquis indiqué dans les préférences Arduino IDE. Relance l’IDE.
4. Prépare [la microSD et ses deux pistes](../fabrication/audio/README.md), puis commence par le [test filaire](../fabrication/README.md#c%C3%A2blage). Ouvre le moniteur série à **115200 bauds**.

## Appairer les deux cartes

1. Carte par carte, téléverse `SAIC_Radar` et `SAIC_Audio` par USB, sans autre alimentation. Ouvre le moniteur série et relève la ligne `MAC station` au redémarrage. Cette première compilation permet de récupérer les adresses.
2. Dans le dossier `firmware`, lance la commande ci-dessous avec Python 3. Remplace les deux adresses d’exemple par les adresses affichées. Le script crée deux fichiers `radio_privee.h` avec des clés aléatoires. Garde ces fichiers sur ton ordinateur.

   ```text
   python3 configurer_radio.py --radar 02:00:00:00:00:01 --audio 02:00:00:00:00:02
   ```

3. Téléverse à nouveau les deux programmes. Les deux cartes utilisent le canal 6 et une liaison directe ESP-NOW chiffrée, sans routeur. Pour refaire l’appairage ou choisir un autre canal, relance le script avec `--renouveler`, éventuellement `--canal`, puis reprogramme les deux cartes.
4. Sur table et interrupteur ouvert, vérifie que le récepteur affiche d’abord `DFPlayer pret`, puis `Liaison radio etablie`. Attends `Zone libre`, ferme l’interrupteur sur GPIO26 et approche. Tu dois voir les trois étapes du tableau de [dépannage](../fabrication/README.md#d%C3%A9pannage).

Le radar transmet chaque changement et renvoie son état environ toutes les 400 ms. La carte audio ne lance qu’une piste par nouvelle présence détectée quand elle est armée. Une zone déjà occupée au rétablissement du lien doit d’abord se libérer. Le désarmement coupe la lecture. Au bout d’environ 1,8 s sans état valide, le récepteur signale la perte de liaison et arrête la piste.

Pour vérifier les versions en ligne de commande avec Arduino CLI, depuis `firmware` après installation du paquet ESP32 et de la bibliothèque DFPlayer :

```sh
arduino-cli compile --fqbn esp32:esp32:esp32doit-devkit-v1 --libraries libraries SAIC_Etabli
arduino-cli compile --fqbn esp32:esp32:esp32doit-devkit-v1 --libraries libraries SAIC_Radar
arduino-cli compile --fqbn esp32:esp32:esp32doit-devkit-v1 --libraries libraries SAIC_Audio
```

Les résultats de compilation et les [essais sur le montage physique](../fabrication/ESSAIS.md) sont documentés séparément. [Référence ESP-NOW d’Espressif](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/network/esp_now.html)
