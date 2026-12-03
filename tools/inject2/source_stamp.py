#!/usr/bin/env python3

"""Write a C file that defines Inject2_Compile_GetSourceHash(), a 64-bit hash of
the sources that decide what the mod compiler produces. The pack cache is keyed
on it, so a change to the compiler invalidates the packs and a rebuild without a
change does not.
"""

from __future__ import annotations

import argparse
import hashlib
from pathlib import Path


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--output", required=True, type=Path)
    parser.add_argument("sources", nargs="+", type=Path)
    args = parser.parse_args()

    digest = hashlib.sha256()
    for path in sorted(args.sources, key=lambda p: p.name):
        digest.update(path.name.encode())
        digest.update(b"\0")
        digest.update(path.read_bytes())
        digest.update(b"\0")
    value = int.from_bytes(digest.digest()[:8], "little")

    args.output.write_text(
        "#include <trx/game/inject2/compile.h>\n\n"
        "uint64_t Inject2_Compile_GetSourceHash(void)\n"
        "{\n"
        f"    return UINT64_C(0x{value:016x});\n"
        "}\n"
    )


if __name__ == "__main__":
    main()
