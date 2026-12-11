# Vérifier le S.A.I.C. Bluetooth

[Montage](README.md) · [Alimentation](ALIMENTATION.md) · [Code et réglages](../firmware/README.md)

## Contrôles sur fichiers

- Firmware destiné au DOIT ESP32 DevKit V1, compilé avec le profil ESP32 Dev Module / Huge APP et Arduino-ESP32 3.3.8, avec les fichiers d’exemple vides puis avec des paramètres fictifs.
- Quinze pistes MP3 vérifiées sur ordinateur. Lecture sur le DFPlayer réel à essayer.
- Nouvelle implantation Blender à deux boîtiers et six pièces STL vérifiées numériquement. Cotes et visserie à contrôler dans la boîte réelle.

## Essai sur table

- [ ] **Vérifier les alimentations.** Confirme le 5 V aux bornes du radar et du DFPlayer. Débranche l’autre alimentation de l’ESP32 avant de connecter son USB de programmation. Commence à faible volume.
- [ ] **Tester le son.** Prépare les quinze fichiers sur la microSD. Attends que le DFPlayer soit prêt, puis lance `1`, `2`, `3` et arrête avec `0`. La commande `t` teste le DAC GPIO25 si tu y as raccordé une entrée audio adaptée.
- [ ] **Valider le BLE seul.** Place le radar à environ 1 m du boîtier audio, avec les fils UART du radar débranchés. Tape `d` et confirme le statut BLE avec des distances et énergies qui évoluent. Appareil armé, fais cinq passages et compte les scènes automatiques entendues. Entre deux passages, attends au moins trois secondes sans cible retenue.
- [ ] **Couper puis rétablir le BLE.** Débranche le radar et vérifie que les mesures deviennent indisponibles et qu’aucune nouvelle scène n’est déclenchée par le radar hors ligne. Une scène déjà lancée peut continuer. Rallume le radar et vérifie avec `d` que les mesures BLE reviennent.
- [ ] **Vérifier le secours UART.** Hors tension, raccorde [le câble UART et sa masse commune](README.md#secours-uart). Avec le BLE désactivé sur le radar ou désactivé dans sa configuration locale, confirme la mention UART avec `d`. Réactive le BLE et confirme qu’il reprend la priorité.
- [ ] **Tester Blynk si configuré.** Vérifie armement, désarmement, volume, commandes de lecture et état du radar. Vérifie la réception de l’événement de présence avec un appareil de test. Coupe ensuite l’accès Wi-Fi et vérifie que la détection et la lecture locales continuent si l’appareil est armé.
- [ ] **Essayer le montage à blanc.** Imprime le gabarit avant le berceau. Vérifie les deux bossages, la tenue de la batterie et la fermeture du couvercle sans écraser sa fiche ni le câble 5 V.

## Essai porte fermée

- [ ] Place les boîtiers à leurs emplacements, ferme les deux couvercles et la porte. Mesure la distance entre le radar et l’ESP32, la hauteur du radar et la distance d’écoute.
- [ ] Fais **20 passages dans la zone** en laissant le radar détecter une zone libre entre les passages. Compte les sons entendus et mesure le délai entre le franchissement d’un repère et le premier son sur cinq passages réussis. Une vidéo permet d’estimer ces délais.
- [ ] Fais **10 passages hors zone**, puis observe **10 minutes sans passage volontaire**. Relève les déclenchements indésirables et les ratés.
- [ ] Vérifie l’audibilité à l’extérieur, le niveau de volume utilisé et la reprise BLE après une coupure. Mesure l’autonomie à partir d’une batterie complètement chargée et vérifie qu’elle ne s’éteint pas alors que le radar est alimenté en zone libre.

## Mesures à transmettre

| Sujet | Données à relever |
| --- | --- |
| Batterie et alim. audio | Modèle de batterie, capacité, sortie en V/A, type de fiche, encombrement fiche branchée. 5 V mesurés au radar en zone libre et pendant les essais, durée avant coupure. Référence et polarité du bloc audio et 5 V du lecteur pendant la lecture. |
| Mécanique | Entraxe en mm des bossages Diall, diamètre et profondeur utile des trous, diamètre et longueur sous tête des vis. Fermeture avec fiche branchée et emplacement du passage d’alimentation du boîtier audio. |
| Sur table | Cinq essais BLE, lecture des pistes manuelles, résultat de la reprise BLE et du secours UART. Note les messages de diagnostic en cas d’échec et le résultat Blynk si testé. |
| Porte fermée | Matériau de la porte, distance radar–ESP32, hauteur et réglages du radar, portée utile, réussites sur 20, faux déclenchements hors zone et en 10 minutes, cinq délais et audibilité à l’extérieur. |

Indique « non mesuré » pour les valeurs manquantes. Les résultats physiques de cette version restent à relever.
