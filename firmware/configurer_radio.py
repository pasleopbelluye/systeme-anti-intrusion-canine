# SPDX-License-Identifier: MIT
"""Crée les deux fichiers privés d'appairage à partir des MAC station affichées."""
import argparse
from pathlib import Path
import re
from secrets import token_bytes


def adresse_station(texte):
    if not re.fullmatch(r"(?:[\da-fA-F]{2}:){5}[\da-fA-F]{2}", texte, flags=re.ASCII):
        raise argparse.ArgumentTypeError("attendu : 6 octets sous la forme XX:XX:XX:XX:XX:XX")
    adresse = bytes.fromhex(texte.replace(":", ""))
    if adresse[0] & 1 or not any(adresse):
        raise argparse.ArgumentTypeError("attendu : l'adresse MAC station d'une carte")
    return adresse


def octets(valeur):
    return "{" + ", ".join(f"0x{octet:02x}" for octet in valeur) + "}"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--radar", required=True, type=adresse_station)
    parser.add_argument("--audio", required=True, type=adresse_station)
    parser.add_argument("--canal", type=int, choices=range(1, 12), default=6)
    parser.add_argument("--renouveler", action="store_true", help="remplacer la paire et générer de nouvelles clés")
    args = parser.parse_args()
    if args.radar == args.audio:
        parser.error("les deux cartes doivent avoir des MAC différentes")

    racine = Path(__file__).resolve().parent
    cibles = [(racine / "SAIC_Radar" / "radio_privee.h", args.audio),
              (racine / "SAIC_Audio" / "radio_privee.h", args.radar)]
    if not args.renouveler and any(chemin.exists() for chemin, _ in cibles):
        parser.error("configuration déjà présente : utilise --renouveler pour remplacer les deux fichiers")

    pmk, lmk = token_bytes(16), token_bytes(16)
    for chemin, pair in cibles:
        mode = "w" if args.renouveler else "x"
        with chemin.open(mode, encoding="utf-8") as fichier:
            fichier.write(
                "// Configuration privée générée pour cette paire.\n"
                "#pragma once\n#define SAIC_RADIO_CONFIGUREE\n"
                f"constexpr ReglagesRadio RADIO{{{args.canal}, {octets(pair)}, {octets(pmk)}, {octets(lmk)}}};\n"
            )
    print("Deux configurations créées. Téléverse les deux programmes et garde ces fichiers privés.")


if __name__ == "__main__":
    main()
