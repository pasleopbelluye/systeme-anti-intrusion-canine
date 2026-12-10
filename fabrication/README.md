# Fabriquer et réparer le S.A.I.C.

[Accueil](../README.md) · [🔧 Matériel](#matériel) · [🔌 Câblage](#câblage) · [📐 Boîtier 3D](#boîtier-3d) · [✅ Vérifications](#vérifications) · [🧰 Dépannage](#dépannage)

Commence sur l’établi avec **un ESP32 et deux pistes audio**. Une fois la chaîne vérifiée, consulte le montage à deux modules pour placer la détection et la diffusion de part et d’autre de la porte. [Guide mécanique de la révision 120 × 80 mm](revision-120x80/README.md)

![Les deux modules du S.A.I.C. avec le tiroir audio et la boîte radar ouverts](revision-120x80/apercu-deux-modules.jpg)

## Matériel

| Qté | Pour l’essai sur établi |
| --- | --- |
| 1 | Radar Hi-Link **HLK-LD2410C** avec connecteur |
| 1 | **ESP32 DevKit V1** à 30 broches, ESP-WROOM-32 |
| 1 + 1 | **DFPlayer Mini HW-247A** et microSD FAT32 ≤ 32 Go |
| 1 + 1 | Ampli mono **HW-327 / TPA3118D2** et **Dayton Audio PC105-4** (4 Ω) |
| 1 + 1 | Bloc secteur fermé **12 V CC / 3 A** et convertisseur **LM2596S** réglé à 5 V |
| 1 + 1 | Interrupteur d’armement et résistance 1 kΩ |
| Selon le montage | Fils, connecteurs, support de câblage et câble USB de programmation |

| Qté | À ajouter pour les deux boîtiers |
| --- | --- |
| 1 + 1 | Second DevKit V1 30 broches et boîte **Diall 3013BD 160 × 135 × 65 mm** |
| 1 + 1 | Batterie USB 5 V fixe et adaptateur USB à bornes. [Choisir et câbler la batterie](ALIMENTATION.md) |
| 1 | Protoboard 120 × 80 mm pour le tiroir audio |
| 1 de chaque | Coque, tiroir, grille, support ESP32, berceau radar et support batterie. [STL et gabarit](revision-120x80/README.md#fichiers-3d) |
| 1 + 2 | Sangle auto-agrippante 15 mm et vis avec rondelles pour les deux bossages. Dimensions à relever avec le gabarit. [Mesures à relever avant achat](ESSAIS.md#mesures-%C3%A0-transmettre) |
| 4 + 4 | Vis nylon M2,5 courtes et rondelles isolantes Ø9 mm pour la protoboard |
| Selon le montage | Vis M3 compatibles avec les quatre fixations de la coque audio, fixations du haut-parleur, joint, cales du berceau radar et fixation du support ESP32. Mesure les longueurs sur la coque et les pièces réelles. |

**Outillage** · Multimètre, tournevis, pied à coulisse, imprimante 3D et outillage adapté au câblage choisi.

## Câblage

![Frise 3D du montage sur établi, du radar LD2410C à l’ESP32 puis au DFPlayer Mini, à l’amplificateur TPA3118D2 et au haut-parleur Dayton.](visuels/chaine-sur-etabli.webp)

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

1. Copie les [deux aboiements de test](audio/README.md) dans `mp3/0001.mp3` et `mp3/0002.mp3` à la racine d’une carte FAT32. Insère la carte avant de mettre le lecteur sous tension.
2. Prépare Arduino IDE et téléverse [SAIC_Etabli.ino](../firmware/SAIC_Etabli/SAIC_Etabli.ino). [Installation et versions des dépendances](../firmware/README.md#pr%C3%A9parer-arduino-ide)
3. Démarre interrupteur ouvert et ouvre le moniteur série à 115200 bauds. Une fois le lecteur prêt, arme à faible volume et entre dans la zone. Le montage joue une piste par présence et alterne les deux fichiers. Ouvre l’interrupteur pour arrêter la lecture.

## Boîtier 3D

Le module intérieur utilise un **tiroir audio pour protoboard 120 × 80 mm**. Le module extérieur regroupe le radar vertical, l’ESP32 et la batterie dans la boîte Diall. Pour préparer les pièces et vérifier leur implantation, ouvre le guide mécanique. [Fichiers Blender et STL](revision-120x80/README.md#fichiers-3d) · [Galerie 3D et détails du montage](revision-120x80/README.md#galerie-3d)

![Coulissement du tiroir et apparition de la protoboard montée](revision-120x80/galerie/tiroir-coulissant.gif)

*Accès à l’ESP32, au lecteur et à l’ampli par le tiroir arrière.* [Voir le tiroir de dessus et la façade Ø11 mm](revision-120x80/README.md#galerie-3d)

### Liaison entre les deux modules

L’ESP32 extérieur transmet l’état du radar. L’ESP32 intérieur reçoit cet état et commande le DFPlayer quand l’interrupteur est fermé. Le radar reste sur GPIO27 côté extérieur. Côté intérieur, l’interrupteur, le lecteur et l’ampli reprennent le câblage du tableau ci-dessus. Chaque boîtier a sa propre alimentation.

[Alimentation des deux boîtiers](ALIMENTATION.md) · [Programmes et appairage ESP-NOW](../firmware/README.md#appairer-les-deux-cartes) · [Montage extérieur Diall](revision-120x80/README.md#monter-le-radar-ext%C3%A9rieur)

### Régler le radar

1. Alimente le radar, active le Bluetooth du téléphone et ouvre **HLKRadarTools**, l’application indiquée par Hi-Link. Sélectionne le radar dans la liste des modules proches. Relève les réglages actuels avant de les changer. [Notice Hi-Link, connexion à l’application](https://h.hlktech.com/download/HLK-LD2410C-24G/1/HLK%20LD2410C%E7%94%9F%E5%91%BD%E5%AD%98%E5%9C%A8%E6%84%9F%E5%BA%94%E6%A8%A1%E7%BB%84%E8%AF%B4%E6%98%8E%E4%B9%A6%20V1.09.pdf#page=14)
2. Délimite au sol la zone à surveiller. Avec une résolution configurée à 0,75 m, pars d’environ 3 m pour un essai court et ajuste les limites de détection mobile et immobile. C’est une valeur de départ proposée. Vérifie la distance à laquelle ton radar réagit.
3. Ferme le couvercle et fais trois séries de passages, dans la zone, sur ses bords et hors zone. Ajuste la sensibilité par zone si le radar réagit au trottoir. Relève aussi le délai de retour à « Zone libre ». [Manuel Hi-Link LD2410C](https://atta.szlcsc.com/upload/public/pdf/source/20240914/B05FAB673DEA8E2DA4942DF421E9CC23.pdf#page=8)

## Vérifications

| Essai | Résultat attendu |
| --- | --- |
| Approcher dans la zone, appareil armé | Une piste démarre. Rester devant le radar ne relance pas le son. |
| Quitter la zone, puis revenir | La piste suivante démarre. |
| Désarmer pendant la lecture | La lecture s’arrête. Une nouvelle approche ne déclenche aucun son. |
| Passer hors de la zone à surveiller | Le dispositif reste silencieux après réglage et orientation du radar. |
| Écouter depuis l’extérieur, porte fermée | Les sons sont audibles et intelligibles, sans saturation gênante. |

Pour le montage radio, suis la [checklist sur table](ESSAIS.md#essai-sur-table), puis la [checklist porte fermée](ESSAIS.md#essai-porte-ferm%C3%A9e). Les [mesures à transmettre](ESSAIS.md#mesures-%C3%A0-transmettre) permettent de comparer les deux essais.

## Dépannage

### Repérer le radar et la batterie

![Animation de l’ouverture de la boîte extérieure montrant la batterie en bas, le radar à gauche et le support ESP32 en haut](visuels/ouvrir-boite-radar.gif)

*Ce GIF montre l’ouverture de la boîte avec l’implantation mécanique antérieure.* Débranche la batterie avant d’intervenir sur le module radar et coupe le bloc secteur avant d’ouvrir le module audio. [Voir la nouvelle implantation indicative](revision-120x80/support-batterie/Batterie_dans_boite.png) · [🔋 Retirer la batterie et vérifier sa fixation](revision-120x80/support-batterie/README.md#essai-avant-impression-complète)

### Trouver la panne

| Étape radio | Indice au moniteur série | Si l’indice manque |
| --- | --- | --- |
| Détection extérieure | Émetteur · `Radar : Presence` | Contrôle le 5 V du radar, GND, OUT → GPIO27 et les réglages de zone. |
| Réception intérieure | Récepteur · `Radio recue : Presence` | Approche les cartes. Contrôle les deux adresses MAC station, le canal, les fichiers d’appairage et l’alimentation extérieure. |
| Commande de lecture | Récepteur · `Lecture demandee` | Vérifie l’armement et le message `DFPlayer pret`. Après une reconnexion en zone occupée, sors de la zone puis reviens. Si la commande apparaît sans son, teste la chaîne filaire et la microSD. |

| Symptôme | Vérification à faire en premier |
| --- | --- |
| Aucune réaction du radar | Mesure le 5 V et vérifie dans le moniteur série que l’état change à l’approche et au départ. Teste le radar à découvert, puis derrière sa fenêtre plastique. |
| Le radar réagit, mais aucun son | Vérifie que le lecteur est détecté au démarrage. Contrôle les broches RX/TX, la masse commune, le volume, le dossier `mp3` et les deux noms de fichiers. Puis vérifie le signal entre la sortie DAC et l’ampli. |
| Le son grésille ou l’ESP32 redémarre | Réduis le volume. Mesure les rails 12 V et 5 V pendant la lecture. Éloigne les fils de signal des fils du haut-parleur et vérifie les masses et prises. |
| Le système déclenche en permanence | Observe l’état « Zone libre ». Oriente le radar hors du trottoir et diminue la portée par zone avec HLK Radar Tool. Compare capot monté et démonté. |
| Une carte doit être remplacée | Coupe l’alimentation, photographie les branchements, retire le tiroir et remplace un module à la fois. Refais les vérifications sur l’établi avant de refermer. |
