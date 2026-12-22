"""Turns tools/cnn.bin and tools/snn.bin into the headers the DFX program includes."""
import pathlib

root = pathlib.Path(__file__).resolve().parent.parent
for n in ("cnn", "snn"):
    data = (root / "tools" / f"{n}.bin").read_bytes()
    rows = [",".join(map(str, data[i:i + 32])) + "," for i in range(0, len(data), 32)]
    (root / "firmware/dfx" / f"{n}_bin.h").write_text(
        f"/* partial bitstream {n}.bin, {len(data)} bytes */\n#define {n.upper()}_BIN_SIZE {len(data)}U\n"
        f"static const unsigned char {n}_bin[{n.upper()}_BIN_SIZE] __attribute__((aligned(64))) = {{\n"
        + "\n".join(rows) + "\n};\n")
    print(n, len(data))
