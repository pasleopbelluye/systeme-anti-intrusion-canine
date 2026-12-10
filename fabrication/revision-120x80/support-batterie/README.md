# Support de batterie vissé pour le S.A.I.C.

[Montage du radar extérieur](../README.md#monter-le-radar-extérieur) · [Fichiers 3D du S.A.I.C.](../README.md#fichiers-3d)

Le berceau se fixe sur les deux bossages centraux au fond de la boîte de dérivation. La batterie se pose par le dessus sur deux rails. Les butées limitent son déplacement dans le plan du fond et une sangle auto-agrippante de 15 mm la retient quand la boîte est à la verticale ou retournée. Le passage entre les butées de chaque petit côté laisse un accès au connecteur. Deux petites cales souples peuvent reprendre le jeu latéral au besoin.

![Berceau avec lumières de fixation au centre et passages de sangle sur les côtés](Support_batterie.png)

![Implantation indicative de la batterie sanglée dans la boîte Diall](Batterie_dans_boite.png)

## Identifier la boîte et les fixations

L’étiquette du boîtier photographié indique **Diall 3013BD**, **EAN 3663602794165**, **160 × 135 × 65 mm** hors tout, **ABS**, **IP55**, huit passe-câbles de Ø32 mm et deux de Ø40 mm. La fiche Brico Dépôt du même EAN confirme les 135 × 160 mm et le couvercle clipsé. La page française de Castorama affiche d’autres dimensions pour le même EAN. L’étiquette du boîtier photographié fait foi. [Brico Dépôt](https://www.bricodepot.fr/p/3663602794165/boite-de-derivation-135x160mm) · [Castorama France](https://www.castorama.fr/boite-de-derivation-exterieure-avec-10-passe-cables-et-systeme-de-verrouillage-integre-diall-200-x-140-x-75-mm/3663602794165_CAFR.prd)

![Les deux bossages centraux à essayer sont entourés sur la photo](Bossages_Diall_reperes.jpg)

Sur la photo du fond ci-dessus, les deux bossages entourés se trouvent sur l’axe du côté de 160 mm. Les fermetures d’angle restent libres. Aucun plan coté consulté ne donne l’entraxe des bossages ni le diamètre, le pas et la profondeur utiles de leurs trous. La photo ne permet pas de confirmer un filetage ou un insert.

- **Entraxe du prototype** · 86 mm, valeur de départ estimée à partir de la photo sans échelle. Deux lumières de 5,2 × 22,2 mm donnent une plage géométrique de 69 à 103 mm pour des vis alignées sur le même axe. Le jeu réel dépend des tiges, des rondelles et de l’impression.
- **Vis à confirmer sur le boîtier** · Si des vis de fixation sont déjà prévues pour ces bossages, vérifier qu’elles restent assez longues après ajout des 4,4 mm de l’embase et de la rondelle. Si les bossages sont nus, relever le diamètre et la profondeur des trous ainsi que la matière avant de choisir une vis ou un insert adapté. La fiche EJOT illustre pourquoi les dimensions d’un avant-trou dépendent de la vis et du plastique. [Guide EJOT pour la fixation directe dans le plastique](https://www.ejot.com/medias/sys_master/Industry_Flyer/Industry_Flyer/h11/hc7/9331662782494/EJOT-DELTA-PT-Flyer-08.23-en.pdf)
- **Dégagement sous la batterie** · 4 mm entre le dessus de l’embase centrale et le plan d’appui. Choisir une tête plate sur le dessous et une rondelle qui couvre la largeur de la lumière. Leur hauteur cumulée doit rester inférieure à 4 mm pour laisser un jeu sous la batterie. Vérifier également que les pointes des vis restent dans les bossages et que les autres reliefs du fond ne font pas basculer le support.

## État de l’art

| Solution | Application ici |
| --- | --- |
| Berceau ouvert, butées et sangle réutilisable | Retenue dans les trois directions, accès au connecteur, dépose rapide. La sangle absorbe une partie de la variation de hauteur. C’est la solution modélisée. |
| Boîtier imprimé à encliquetage | Maintien compact, avec des clips à ajuster aux dimensions exactes du bloc et au matériau imprimé. Un montage de piles vissé dans un étui imprimé illustre cette approche. [Adafruit](https://learn.adafruit.com/brick-compatible-battery-case/overview) · [Guide de conception des clips Formlabs](https://formlabs.com/blog/designing-3d-printed-snap-fit-enclosures/) |
| Bride rigide et patin souple | Retenue vissée et deux points d’appui possibles. Demande une cote de hauteur précise et un démontage supplémentaire pour sortir la batterie. |

Pour refaire la pièce, utiliser un **pied à coulisse** pour l’entraxe, la profondeur des trous et l’encombrement réel avec le câble branché. Deux tiges identiques placées dans les trous aident à mesurer l’entraxe. Mesurer l’écart extérieur entre elles et soustraire leur diamètre.

**Blender** sert à modifier le support, visualiser l’implantation et exporter les STL. Les dimensions principales sont regroupées dans `modeliser_support.py`. **FreeCAD** permettrait de construire une variante avec des esquisses cotées si les dimensions sont amenées à changer régulièrement. **Bambu Studio** sert à l’orientation et au tranchage des deux STL. [Blender 3D Print Toolbox](https://extensions.blender.org/add-ons/print3d-toolbox/) · [FreeCAD](https://www.freecad.org/features.php?lang=com) · [Guide Bambu Lab](https://csm.bblcdn.com/hub/7c58718aaa2e40edab56efb87419a96a.pdf#page=48)

## Essai avant impression complète

1. Imprimer le [gabarit](Gabarit_vis_Diall_3013BD.stl) à plat. Il reprend les lumières de la pièce et fait seulement 19 × 119,6 × 2,3 mm. Le poser sur les deux bossages pour vérifier l’alignement et obtenir l’entraxe au pied à coulisse. L’épaisseur du gabarit diffère de celle du berceau, donc dimensionner les vis pour le berceau. Mesurer aussi le diamètre et la profondeur utiles de chacun des deux trous, puis la longueur des vis sous la tête. [Fiche de relevé](../../ESSAIS.md#mesures-%C3%A0-transmettre)
2. Mesurer le bloc avec ses reliefs et son câble branché. Le logement fait 112,4 × 87,4 mm pour la batterie annoncée d’environ 110 × 85 × 25 mm. Vérifier aussi la largeur disponible au fond, le passage de la sangle dessous, la présence du support radar existant et la place du support ESP32. Le rendu montre les volumes indicatifs du radar, du support ESP32 et du connecteur. La fixation ESP32 en bout et les dégagements sont à vérifier dans la boîte. Ajuster les paramètres du modèle si un relief ou une carte gêne.
3. Pour l’essai sur la Bambu Lab A1, importer le [STL du support](Support_batterie_Diall_3013BD_V1.stl) en millimètres, posé à plat, buse de 0,4 mm, couche de 0,20 mm et quatre parois. Le PLA noir convient à l’essai d’ajustement. Si le boîtier chauffe au soleil, évaluer un filament plus résistant à la chaleur comme le PETG. Le berceau fait 99,8 × 119,6 × 14,4 mm. [Guide des filaments Bambu Lab](https://cdn1.bambulab.com/filament/filament-guide/bcv8wbl4hj/filament-guide-en.pdf#page=1)
4. Passer la sangle sous le support avant de poser les vis. Poser la batterie par le dessus, brancher le câble et tendre la sangle juste assez pour supprimer le jeu. Vérifier à la main que le berceau tient et que la batterie ne se déplace pas lorsque la boîte est tournée. Fermer le couvercle à blanc et vérifier que le câble, le radar et l’ESP32 restent libres, sans pression du couvercle sur la batterie.

Pour retirer la batterie, débranche le câble, ouvre la sangle et soulève le bloc par le dessus.

Le [fichier Blender](Support_batterie_Diall_3013BD.blend) contient une scène du support seul, une scène d’implantation indicative et une scène du gabarit. Pour régénérer les pièces après mesure, modifier les paramètres du script et lancer `blender -b --python modeliser_support.py` depuis ce dossier. Les deux maillages ont été contrôlés comme volumes fermés et connexes. Il reste à vérifier l’ajustement et la tenue sur le boîtier physique.
