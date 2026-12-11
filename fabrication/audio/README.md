# Sons de test du S.A.I.C.

Télécharge [la carte microSD de test v0.3.0](https://github.com/pasleopbelluye/systeme-anti-intrusion-canine/releases/download/v0.3.0/SAIC-Audio-Test-v0.3.0.zip) et place son dossier `mp3` à la racine d’une carte **FAT32**. Insère la carte avant de mettre le lecteur sous tension.

- **0001 à 0003** servent aux commandes manuelles.
- **0004 à 0015** servent au déclenchement automatique. Les motifs et les silences gardent les durées attendues par le firmware. Remplace ces versions de test par des scènes de durée correspondante si tu disposes de tes propres fichiers.
- La commande série `t` joue un court extrait CC0 intégré à l’ESP32 sur GPIO25. Le test DAC utilise une entrée audio adaptée.

## Sources CC0

Écoute les deux extraits utilisés pour créer la banque de test. Le [script de génération](generer_tests_ble.py) recrée les quinze MP3 et l’extrait DAC avec FFmpeg.

| Fichier | Source et traitement |
| --- | --- |
| [0001.mp3](https://raw.githubusercontent.com/pasleopbelluye/systeme-anti-intrusion-canine/main/fabrication/audio/mp3/0001.mp3) | « Dog bark 1 » par Sadiquecat. Copie de l’extrait public réencodée en MP3 mono 44,1 kHz. [Source CC0](https://freesound.org/people/Sadiquecat/sounds/850822/) |
| [0002.mp3](https://raw.githubusercontent.com/pasleopbelluye/systeme-anti-intrusion-canine/main/fabrication/audio/mp3/0002.mp3) | « Barking - Solo 1 » par unfa. Passage de quelques secondes, converti en mono 44,1 kHz. [Source CC0](https://freesound.org/people/unfa/sounds/245114/) |

Les deux sons sources sont publiés sous [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/). [Revenir au premier démarrage](../README.md#premier-d%C3%A9marrage)
