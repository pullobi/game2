import os
import re

BLOCKSTATES_DIR = "/Users/doruk/Downloads/minecraft-1.21.4-client/assets/minecraft/blockstates"
OUTPUT_H =   "../src/engine/World/Block/Blocks.h"
OUTPUT_CPP = "../src/engine/World/Block/Blocks.cpp"

def sanitize_name(name):
    # Sanitize block name to a valid C++ enum identifier with BLOCK_ prefix.
    sanitized = re.sub(r'[^a-zA-Z0-9]', '_', name).upper()
    return "BLOCK_" + sanitized

def make_unique(names):
    seen = {}
    unique_names = []
    for name in names:
        base = sanitize_name(name)
        if base not in seen:
            seen[base] = 0
            unique_names.append((name, base))
        else:
            seen[base] += 1
            new_name = f"{base}_{seen[base]}"
            unique_names.append((name, new_name))
    return unique_names

def generate_header(blocks):
    lines = []
    lines.append("#pragma once\n")
    lines.append('#include "Block.h"\n\n')

    # Generate enum BlockID
    lines.append("enum BlockID {\n")
    for i, (_, enum_name) in enumerate(blocks, start=1):
        lines.append(f"    {enum_name} = {i},")
    lines.append("};\n\n")

    # Generate Blocks class with static constants
    lines.append("class Blocks {\npublic:")
    for original_name, enum_name in blocks:
        lines.append(f"    static Block {enum_name};  // {original_name}")
    lines.append("\n    static std::unordered_map<BlockID, Block*> idMap;")
    lines.append("    static std::unordered_map<std::string, Block*> nameMap;\n")
    lines.append("    static void initialize();\n")
    lines.append("};\n")
    return "\n".join(lines)

def generate_cpp(blocks):
    lines = []
    lines.append('#include "Blocks.h"\n')
    for original_name, enum_name in blocks:
        lines.append(f'Block Blocks::{enum_name}("{original_name}", BlockID::{enum_name});')
    lines.append("")  # Blank line before initialize function
    return "\n".join(lines)

def generate_initialize(blocks):
    lines = []
    lines.append("void Blocks::initialize() {")
    for original_name, enum_name in blocks:
        lines.append(f"    idMap[BlockID::{enum_name}] = &{enum_name};")
    for original_name, enum_name in blocks:
        lines.append(f'    nameMap["{original_name}"] = &{enum_name};')
    lines.append("}")
    return "\n".join(lines)

def main():
    files = [f for f in os.listdir(BLOCKSTATES_DIR) if f.endswith(".json")]
    block_names_raw = sorted([os.path.splitext(f)[0] for f in files])

    block_names = make_unique(block_names_raw)

    header_code = generate_header(block_names)
    cpp_code = generate_cpp(block_names)
    initialize_code = generate_initialize(block_names)

    with open(OUTPUT_H, "w") as f:
        f.write(header_code)
    with open(OUTPUT_CPP, "w") as f:
        f.write(cpp_code)
        f.write("\n\n")
        f.write(initialize_code)
        f.write("\n")

    print(f"Generated {OUTPUT_H} and {OUTPUT_CPP} for {len(block_names)} blocks.")

if __name__ == "__main__":
    main()