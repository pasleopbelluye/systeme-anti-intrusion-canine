# Validation du S.A.I.C.

[Guide de fabrication](README.md) · [Alimentation](ALIMENTATION.md) · [Pièces 3D](revision-120x80/README.md)

Les résultats ci-dessous décrivent cette version. Les résultats d’un autre montage doivent préciser la référence des cartes, le code utilisé, la batterie, la position du radar et l’emplacement des deux boîtiers.

## Contrôles sur fichiers

| Contrôle | Statut |
| --- | --- |
| Programmes Arduino, cible DOIT ESP32 DEVKIT V1 | Les trois programmes compilent avec Arduino CLI 1.6.0, Arduino-ESP32 3.3.8 et DFRobotDFPlayerMini 1.0.6. Les deux programmes radio ont été compilés avec et sans configuration locale. |
| Fichiers audio | Deux MP3 décodés sur ordinateur, mono 44,1 kHz. Lecture et niveau à vérifier sur le DFPlayer réel. |
| STL du tiroir et du support ESP32 | Préparés dans Bambu Studio pour A1, buse 0,4 mm, PLA noir, 0,20 mm et quatre parois |
| STL du berceau batterie et du gabarit | Maillages fermés vérifiés, ajustement physique à contrôler |

## Essais à réaliser sur le montage réel

Coche les étapes au fur et à mesure. Les résultats restent à relever sur le prototype. Garde la même version des programmes et le même volume pour comparer les essais.

### Essai sur table

- [ ] **Préparer et identifier les cartes.** Marque l’ESP32 du radar et celui de l’audio. Programme-les avec les deux fichiers générés par l’[appairage](../firmware/README.md#appairer-les-deux-cartes). Insère la microSD avant de mettre le DFPlayer sous tension. Garde l’interrupteur ouvert au démarrage.
- [ ] **Vérifier l’alimentation.** Pour lire les messages des deux ESP32 sur table, alimente-les d’abord par leurs câbles USB. Alimente le radar et le DFPlayer sur leurs rails 5 V respectifs. Garde une masse commune dans chaque module. Les entrées 5 V/VIN des ESP32 alimentés par USB restent libres. Lors du passage sur batterie à la dernière étape, débranche l’USB de l’ESP32 extérieur avant de le raccorder au 5 V de la batterie. Mesure entre VCC et GND au radar et entre 5 V/VIN et GND à son ESP32, d’abord en zone libre puis pendant des déclenchements. Vérifie aussi la sortie 5 V du convertisseur côté audio pendant la lecture. [Schéma d’alimentation](ALIMENTATION.md)
- [ ] **Voir le premier échange.** Place les deux ESP32 à environ 1 m l’un de l’autre. Côté audio, relève `DFPlayer pret`, puis `Liaison radio etablie`. Attends `Radio recue : Zone libre`, arme à faible volume et entre dans la zone. Vérifie la suite `Radar : Presence` → `Radio recue : Presence` → `Lecture demandee` → son audible. Si tu changes de port, garde les messages du dernier essai et précise de quelle carte ils viennent. Lors de l’essai sur batterie, utilise les messages du récepteur et le son pour suivre le déclenchement.
- [ ] **Répéter cinq passages.** Pour chacun, attends le retour à `Zone libre` avant la nouvelle approche. Une présence prolongée doit produire une seule lecture et les deux pistes doivent alterner. Note combien de passages ont donné un son et à quelle étape un échec éventuel s’est produit.
- [ ] **Tester le désarmement.** Ouvre l’interrupteur pendant qu’un son joue. Le son doit s’arrêter et une nouvelle approche en position désarmée doit rester silencieuse. Pour que le test soit observable, lance-le pendant la piste longue `0002.mp3`.
- [ ] **Tester la perte de liaison.** Pendant la piste longue, coupe l’alimentation du radar et note le délai jusqu’à l’arrêt du son. Environ 1,8 s est le délai programmé depuis le dernier paquet reçu. Rallume le radar en gardant la zone occupée. Attends que la liaison revienne, sors, puis reviens. Le son doit repartir à la nouvelle présence.
- [ ] **Tester la batterie au repos et l’ajustement à blanc.** Laisse le module extérieur alimenté par batterie 15 minutes en zone libre, puis refais une approche. Essaie le gabarit et les vis sur les bossages, branche la fiche de la batterie et vérifie que le couvercle ferme sans forcer ni pincer les câbles.

Passe à l’essai porte fermée quand la chaîne complète déclenche sur table et que l’origine des éventuels échecs est comprise.

### Essai porte fermée

- [ ] **Noter l’installation.** Place le radar dehors et l’enceinte dedans. Ferme les deux boîtiers et la porte. Mesure la distance entre les ESP32, la hauteur du radar et la distance d’écoute à l’extérieur. Note le matériau de la porte, l’orientation du radar, ses réglages et le volume utilisé.
- [ ] **Faire 20 passages dans la zone.** Marque au sol la limite visée. Pars de la zone libre et utilise le même trajet et une allure comparable. Note le nombre de sons entendus sur 20 et les distances où la détection devient irrégulière. Sur cinq passages réussis, mesure du franchissement du repère au premier son. Une vidéo avec le repère visible et le son audible suffit pour obtenir une estimation. Indique la méthode utilisée.
- [ ] **Faire 10 passages hors zone.** Note le nombre de déclenchements sur 10. Confirme par 10 minutes sans passage volontaire et compte les déclenchements observés pendant ce créneau.
- [ ] **Écouter à l’extérieur.** À une distance mesurée, note si les aboiements sont audibles et reconnaissables, et si le son sature. Si tu disposes d’un sonomètre, ajoute le niveau mesuré et la distance.
- [ ] **Vérifier l’alimentation sur la durée.** Note la durée de fonctionnement depuis une charge complète jusqu’à l’arrêt normal de la batterie, sous surveillance. Si tu arrêtes l’essai avant, indique la durée observée et précise que la batterie fonctionnait encore.

## Mesures à transmettre

| Sujet | Données à m’envoyer |
| --- | --- |
| Cartes et essai sur table | Références des deux ESP32, version du code, essais réussis sur 5. Si un essai échoue, indique le dernier message utile vu sur chaque carte. Donne aussi le délai de coupure du son et indique si la reprise et le désarmement fonctionnent. |
| Batterie extérieure | Marque, modèle, capacité affichée avec son unité (mAh ou Wh), sortie annoncée en V et A, type de prise et dimensions avec la fiche branchée. Ajoute le **5 V mesuré en volts** au radar et à son ESP32 au repos et pendant les essais, la durée de veille observée et l’autonomie mesurée. Une photo de l’étiquette et de la fiche suffit pour les références. |
| Boîte Diall et vis | Entraxe **centre à centre**, diamètre et profondeur utile des deux trous, Ø et longueur des vis **sous tête**, tous en mm. Indique si le gabarit se pose à plat et si le couvercle ferme câble branché. Une photo de l’implantation ouverte aide à repérer les dégagements. [Repères sur la photo](revision-120x80/support-batterie/README.md#identifier-la-bo%C3%AEte-et-les-fixations) |
| Boîtier audio | Tension, courant et polarité inscrits sur le bloc d’alimentation, 5 V mesurés au DFPlayer pendant la lecture, type d’embase et cotes du passage utilisé. [Entrée du boîtier audio](ALIMENTATION.md#passage-arri%C3%A8re-du-tiroir) |
| Porte fermée | Matériau de la porte, distance entre les deux ESP32, hauteur et réglages du radar, distance de détection utile, réussites sur 20, faux déclenchements sur 10 passages hors zone et en 10 minutes sans passage. Ajoute les **cinq délais** en secondes, le volume, la distance d’écoute et ton appréciation de l’audibilité. |

Si une mesure n’a pas pu être faite, inscris « non mesuré ». Donne les valeurs brutes avec leurs unités pour qu’on puisse comparer deux essais.
