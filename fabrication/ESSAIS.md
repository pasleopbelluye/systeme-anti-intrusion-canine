# Vérifier le S.A.I.C. Bluetooth

[Montage](README.md) · [Alimentation](ALIMENTATION.md) · [Code et réglages](../firmware/README.md)

## Contrôles sur fichiers

- Firmware v0.3.1 compilé pour le DevKit V1 avec le profil ESP32 Dev Module / Huge APP et Arduino-ESP32 3.3.8. Les commandes série partagent la logique d’armement avec Blynk. Les essais physiques ci-dessous restent à consigner.
- Quinze pistes MP3 vérifiées sur ordinateur. Lecture sur le DFPlayer réel à essayer.
- Nouvelle implantation Blender à deux boîtiers et six pièces STL vérifiées numériquement. Cotes et visserie à contrôler dans la boîte réelle.

## Essai sur table

Utilise **un seul ESP32**, celui du boîtier audio, avec le radar alimenté séparément. Prépare sa configuration BLE, laisse Blynk désactivé pour ce premier essai et débranche les deux fils UART du radar. Ouvre le moniteur série à **115200 bauds**.

- [ ] **Vérifier les alimentations.** Confirme le 5 V aux bornes du radar et du DFPlayer. Débranche l’autre alimentation de l’ESP32 avant de connecter son USB de programmation. Commence à faible volume.
- [ ] **Tester le son.** Prépare les quinze fichiers sur la microSD. Attends que le DFPlayer soit prêt, puis lance `1`, `2`, `3` et arrête avec `0`. La commande `t` teste le DAC GPIO25 si tu y as raccordé une entrée audio adaptée.
- [ ] **Valider le BLE seul.** Place le radar à environ 1 m du boîtier audio, avec les fils UART du radar débranchés. Tape `d` et confirme le statut BLE avec des distances et énergies qui évoluent. Tape `a`, puis fais cinq passages et compte les scènes automatiques entendues. Avant chaque passage, attends la fin de la scène précédente et au moins trois secondes sans cible retenue.
- [ ] **Armer et désarmer sans Blynk.** Tape `x` et vérifie la confirmation. Fais un passage en laissant les mesures BLE actives. Aucune scène automatique ne doit démarrer. En zone libre, tape `a`, refais un passage, puis tape `x` pendant la scène pour vérifier son arrêt. Si tu écoutes une piste manuelle, arrête-la avec `0`. Attends au moins trois secondes après `x`, sans changer de réglage, redémarre la carte et vérifie qu’elle annonce l’état désarmé. Réarme avec `a` avant de poursuivre.
- [ ] **Couper puis rétablir le BLE.** Débranche le radar et vérifie que les mesures deviennent indisponibles et qu’aucune nouvelle scène n’est déclenchée par le radar hors ligne. Une scène déjà lancée peut continuer. Rallume le radar et vérifie avec `d` que les mesures BLE reviennent.
- [ ] **Vérifier le secours UART.** Hors tension, raccorde [le câble UART et sa masse commune](README.md#secours-uart). Avec le BLE désactivé sur le radar ou désactivé dans sa configuration locale, confirme la mention UART avec `d`. Réactive le BLE et confirme qu’il reprend la priorité.
- [ ] **Tester Blynk si configuré.** Vérifie armement, désarmement, volume, commandes de lecture et état du radar. Vérifie la réception de l’événement de présence avec un appareil de test. Coupe ensuite l’accès Wi-Fi et vérifie que la détection et la lecture locales continuent si l’appareil est armé.
- [ ] **Essayer le montage à blanc.** Imprime le gabarit avant le berceau. Vérifie les deux bossages, la tenue de la batterie et la fermeture du couvercle sans écraser sa fiche ni le câble 5 V.

## Essai porte fermée

- [ ] Place les boîtiers à leurs emplacements, ferme les deux couvercles et la porte. Mesure la distance entre le radar et l’ESP32, la hauteur du radar et la distance d’écoute.
- [ ] Fais **20 passages dans la zone** en attendant la fin de la scène et une zone libre entre les passages. Tu peux arrêter une scène avec `0` après avoir relevé son démarrage. Compte les sons entendus et mesure le délai entre le franchissement d’un repère et le premier son sur cinq passages réussis. Une vidéo permet d’estimer ces délais.
- [ ] Fais **10 passages hors zone**, puis observe **10 minutes sans passage volontaire**. Relève les déclenchements indésirables et les ratés.
- [ ] Vérifie l’audibilité à l’extérieur, le niveau de volume utilisé et la reprise BLE après une coupure. Mesure l’autonomie à partir d’une batterie complètement chargée et vérifie qu’elle ne s’éteint pas alors que le radar est alimenté en zone libre.

## Mesures à transmettre

| Sujet | Données à relever |
| --- | --- |
| Batterie et alim. audio | Modèle de batterie, capacité, sortie en V/A, type de fiche, encombrement fiche branchée. 5 V mesurés au radar en zone libre et pendant les essais, durée avant coupure. Référence et polarité du bloc audio et 5 V du lecteur pendant la lecture. |
| Mécanique | Entraxe en mm des bossages Diall, diamètre et profondeur utile des trous, diamètre et longueur sous tête des vis. Fermeture avec fiche branchée et emplacement du passage d’alimentation du boîtier audio. |
| Sur table | Réussites sur **5** en BLE, lecture manuelle, résultat de `a` et `x` sans Blynk, état annoncé après redémarrage, temps de reprise BLE après remise sous tension du radar et résultat UART si testé. Note les messages de diagnostic en cas d’échec et le résultat Blynk si testé. |
| Porte fermée | Matériau de la porte, distance radar–ESP32, hauteur et réglages du radar, portée utile, réussites sur 20, faux déclenchements sur 10 passages hors zone et en 10 minutes sans passage, cinq délais en secondes, distance d’écoute en mètres et volume réglé (0–30). Si tu as un sonomètre, ajoute le niveau en dB et la distance de mesure. |

Indique « non mesuré » pour les valeurs manquantes. Les résultats physiques de cette version restent à relever.
