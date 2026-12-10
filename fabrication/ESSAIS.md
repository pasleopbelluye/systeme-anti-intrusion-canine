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

| Essai | Méthode et résultat attendu | Résultat à relever |
| --- | --- | --- |
| Alimentation et autonomie | Relever la référence du bloc USB, vérifier le 5 V au radar et à l’ESP32 pendant les émissions, laisser tourner sans mouvement et vérifier que le bloc reste allumé. Mesurer la durée jusqu’à la coupure. | Modèle, capacité, tension min./max. et autonomie |
| Montage mécanique complet | Vérifier les deux bossages avec le gabarit. Mesurer l’entraxe et la visserie. Insérer la batterie et son câble, fixer l’ESP32 et le radar, fermer le couvercle sans contact forcé ni déplacement du bloc. | Entraxe, Ø et longueur des vis, photo et dégagements |
| Chaîne filaire | Armer, entrer et rester dans la zone, sortir puis revenir. Le DFPlayer joue une piste par présence et alterne les deux fichiers. | Version de la carte, présence remontée et deux pistes entendues |
| Chaîne radio | Faire l’essai sur table, puis de part et d’autre de la porte fermée. Suivre la détection, la réception et le lancement de la piste au moniteur série. | Distance entre cartes, délai détection → son et échecs sur 20 passages |
| Coupure et reprise | Couper l’émetteur pendant une lecture. Le récepteur arrête la piste après le délai de perte. Rétablir pendant une présence, puis sortir et revenir. Le son doit reprendre à la nouvelle présence. | Temps d’arrêt, comportement à la reconnexion, stabilité au désarmement |
| Zone de détection | Marquer au sol les limites visées. Faire des passages dans la zone, hors zone et à proximité du trottoir, avec le couvercle fermé. | Portée utile, nombre de ratés, nombre de faux déclenchements et réglages radar |
| Audibilité | Essayer porte fermée et à distance fixe, en commençant à faible volume. Vérifier l’intelligibilité sans saturation. | Distance, position du volume et niveau sonore si mesuré |
| Installation extérieure | Vérifier la pose du coffret, les passe-câbles et le joint du couvercle. Mesurer les conditions auxquelles la boîte et la batterie sont réellement exposées. | Conditions de pose, température et état après essai |

À ce stade, aucune mesure de portée, de délai, de volume ou d’autonomie n’est publiée pour cette variante.
