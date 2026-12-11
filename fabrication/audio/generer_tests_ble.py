"""Génère les pistes DFPlayer et l'extrait du DAC à partir des deux MP3 CC0."""
from pathlib import Path
import re
import subprocess

AUDIO = Path(__file__).resolve().parent
CROQUIS = AUDIO.parents[1] / "firmware" / "ChienBlynk"
DESTINATION = AUDIO / "carte-ble" / "mp3"


def ffmpeg(*args, capture=False, pcm=None):
    return subprocess.run(
        ["ffmpeg", "-nostdin", "-v", "error", *map(str, args)],
        check=True,
        input=pcm,
        stdout=subprocess.PIPE if capture else None,
    ).stdout


def exporter_pistes():
    source = (CROQUIS / "ChienBlynk.ino").read_text()
    durees = re.search(r"SCENE_LENGTH_SECONDS\[\] = \{([^}]+)\}", source).group(1)
    durees = [4, 6, 8, *(int(duree) for duree in durees.split(","))]
    assert len(durees) == 15
    DESTINATION.mkdir(parents=True, exist_ok=True)
    for numero, duree in enumerate(durees, start=1):
        piste = AUDIO / "mp3" / ("0001.mp3" if numero % 2 else "0002.mp3")
        # Un motif au début, puis un second à mi-piste. Le silence garde la durée
        # attendue par le firmware sans répéter des aboiements pendant une minute.
        frequence = 44100
        motif = ffmpeg(
            "-i", piste, "-t", "1.6", "-af", "afade=t=out:st=1.45:d=0.15,volume=-6dB",
            "-ac", 1, "-ar", frequence, "-f", "s16le", "pipe:1", capture=True,
        )
        pcm = bytearray(duree * frequence * 2)
        milieu = duree * frequence
        pcm[:len(motif)] = motif
        pcm[milieu:milieu + len(motif)] = motif
        ffmpeg(
            "-y", "-f", "s16le", "-ar", frequence, "-ac", 1, "-i", "pipe:0",
            "-map_metadata", "-1", "-b:a", "128k", DESTINATION / f"{numero:04}.mp3", pcm=pcm,
        )



def exporter_dac():
    octets = ffmpeg(
        "-i", AUDIO / "mp3" / "0001.mp3", "-t", "0.5",
        "-ac", 1, "-ar", 22050, "-af", "afade=t=out:st=0.42:d=0.08",
        "-f", "u8", "pipe:1", capture=True,
    )
    lignes = [
        "    " + ", ".join(f"0x{octet:02x}" for octet in octets[debut:debut + 16]) + ","
        for debut in range(0, len(octets), 16)
    ]
    texte = (
        "#pragma once\n#include <stdint.h>\n\n"
        "// Extrait CC0 de Dog bark 1, Sadiquecat. Voir fabrication/audio/README.md.\n"
        "constexpr uint32_t BARK_SAMPLE_RATE = 22050;\n"
        "constexpr uint8_t BARK_SAMPLES[] = {\n"
        + "\n".join(lignes) + "\n};\n"
    )
    (CROQUIS / "BarkSample.h").write_text(texte)


if __name__ == "__main__":
    exporter_pistes()
    exporter_dac()
