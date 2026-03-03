import json
import os
from PIL import Image


# === CONFIGURE THESE PATHS ===
CLIENT_DIR="/Users/doruk/Downloads/minecraft-1.21.4-client/"
MODEL_DIR = CLIENT_DIR + "assets/minecraft/models/block"
TEXTURE_DIR = CLIENT_DIR + "assets/minecraft/textures/block"
OUTPUT_DIR = "../resources/assets/textures/block"

os.makedirs(OUTPUT_DIR, exist_ok=True)

TILE_SIZE = 16
ATLAS_WIDTH = TILE_SIZE * 4  # 64
ATLAS_HEIGHT = TILE_SIZE * 3 # 48


FACE_POSITIONS = {
    "up": (1, 0),     # +Y
    "down": (1, 2),   # -Y
    "north": (0, 1),  # -Z
    "east": (1, 1),   # +X
    "south": (2, 1),  # +Z
    "west": (3, 1),   # -X
}

def load_json(file_path):
    with open(file_path, "r") as f:
        return json.load(f)

def resolve_model_textures(model_name, cache=None):
    if cache is None:
        cache = {}

    if model_name in cache:
        return cache[model_name]

    model_path = os.path.join(MODEL_DIR, model_name + ".json")
    if not os.path.isfile(model_path):
        print(f"Model JSON not found: {model_path}")
        cache[model_name] = {}
        return {}

    model = load_json(model_path)
    textures = model.get("textures", {}).copy()

    parent_name = model.get("parent")
    if parent_name:
        if "/" in parent_name:
            parent_name_short = parent_name.split("/")[-1]
        else:
            parent_name_short = parent_name

        parent_textures = resolve_model_textures(parent_name_short, cache)
        for k, v in parent_textures.items():
            if k not in textures:
                textures[k] = v

    cache[model_name] = textures
    return textures

def resolve_texture_name(name, textures_map):

    if not name.startswith("#"):
        return name
    key = name[1:]
    resolved = textures_map.get(key)
    if resolved is None:
        print(f"Warning: texture reference '{name}' not found in textures map.")
        return None
    # If resolved is itself a reference, resolve again (handle chains)
    if resolved.startswith("#") and resolved != name:
        return resolve_texture_name(resolved, textures_map)
    return resolved

def load_texture_image(tex_name):
    # Remove Minecraft namespace prefix if present
    prefixes = ["minecraft:block/", "minecraft:item/"]
    for prefix in prefixes:
        if tex_name.startswith(prefix):
            tex_name = tex_name[len(prefix):]
            break

    path = os.path.join(TEXTURE_DIR, tex_name + ".png")
    if not os.path.isfile(path):
        print(f"Texture file missing: {path}")
        return None
    img = Image.open(path).convert("RGBA")
    if img.size != (TILE_SIZE, TILE_SIZE):
        img = img.resize((TILE_SIZE, TILE_SIZE), Image.Resampling.LANCZOS)
    return img

def build_block_atlas(block_name):
    textures_map = resolve_model_textures(block_name)
    if not textures_map:
        print(f"Skipping {block_name}: no textures resolved.")
        return

    # Faces Minecraft expects on a cube
    cube_faces = ["up", "down", "north", "east", "south", "west"]

    atlas = Image.new("RGBA", (ATLAS_WIDTH, ATLAS_HEIGHT), (0, 0, 0, 0))
    face_drawn = False

    for face in cube_faces:
        # Minecraft uses these keys for textures; fallback rules:
        if face == "up":
            keys_to_try = ["top", "up", "all"]
        elif face == "down":
            keys_to_try = ["bottom", "down", "all"]
        else:
            keys_to_try = ["side", face, "all"]

        tex_name = None
        for key in keys_to_try:
            if key in textures_map:
                tex_name = resolve_texture_name(textures_map[key], textures_map)
                if tex_name:
                    break

        if not tex_name:
            continue

        tex_img = load_texture_image(tex_name)
        if not tex_img:
            continue

        x, y = FACE_POSITIONS[face]
        atlas.paste(tex_img, (x * TILE_SIZE, y * TILE_SIZE))
        face_drawn = True

    if not face_drawn:
        print(f"Atlas for {block_name} is empty. Skipping save.")
        return

    out_path = os.path.join(OUTPUT_DIR, f"{block_name}.png")
    atlas.save(out_path)
    print(f"Saved atlas for {block_name} to {out_path}")

def main():
    model_files = [f[:-5] for f in os.listdir(MODEL_DIR) if f.endswith(".json")]
    print(f"Found {len(model_files)} block models.")
    for block_name in model_files:
        build_block_atlas(block_name)

if __name__ == "__main__":
    main()