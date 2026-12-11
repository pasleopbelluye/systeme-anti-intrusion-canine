#pragma once

// Copier sous le nom RadarSecrets.h. Utiliser le nom BLE complet de son radar.
// Un nom vide laisse le mode Bluetooth désactivé. L'entrée UART reste disponible.
constexpr char RADAR_BLE_NAME[] = "";
// Mot de passe d'usine du LD2410C. Adapter si le module a été configuré autrement.
constexpr char RADAR_PASSWORD[] = "HiLink";
