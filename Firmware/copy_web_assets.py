import os
import shutil
from pathlib import Path

# This script works in two contexts:
#  - PlatformIO: executed as a pre-build extra script, where SCons injects Import().
#  - Pure ESP-IDF / CI: executed standalone (python copy_web_assets.py), where
#    Import() does not exist. The guard below keeps both working.
try:
    Import("env")
except NameError:
    pass

# Paths are resolved relative to this script (Firmware/), not the cwd, so the
# script behaves identically under PlatformIO and standalone invocation.
BASE_DIR = Path(__file__).resolve().parent

# --- CONFIGURATION ---
NUXT_OUTPUT_DIR = BASE_DIR / "extras/WebInterface/.output/public"
DATA_DIR = BASE_DIR / "data/web"

COLOR = {
    "RED": "31",
    "GREEN": "32",
    "YELLOW": "33",
    "BLUE": "34",
}

def coloredString(text, color_code):
    return f"\033[{color_code}m{text}\033[0m"

def copy_web_assets(*args, **kwargs):
    print("\n--- Removing old files ---")
    # Remove old web assets in /data/web
    if DATA_DIR.exists():
        print(f"Cleaning the folder {DATA_DIR}...")
        shutil.rmtree(DATA_DIR)
        print("Old web assets removed.")
    else:
        print("No old web assets found.")

    print("\n--- Copying web optimised files (GZIP) ---")
    
    # 1. Check if the Nuxt build exists
    if not NUXT_OUTPUT_DIR.exists():
        print(f"{coloredString('WARNING', COLOR['YELLOW'])}: The folder {coloredString(NUXT_OUTPUT_DIR, COLOR['BLUE'])} does not exist. The web dashboard will not be available.")
        print(f"-> Run [{coloredString('npm install', COLOR['GREEN'])}] and [{coloredString('npm run generate', COLOR['GREEN'])}] in your [{coloredString('/extras/WebInterface', COLOR['BLUE'])}] folder first!\n")
        return

    # 2. Clean the existing data folder (to avoid old ghost files)
    if DATA_DIR.exists():
        print(f"Cleaning the folder {DATA_DIR}...")
        shutil.rmtree(DATA_DIR)
    
    DATA_DIR.mkdir(parents=True, exist_ok=True)

    # 3. Walk and copy intelligently
    total_size = 0
    file_count = 0

    for root, dirs, files in os.walk(NUXT_OUTPUT_DIR):
        # Create the subfolder structure in /data
        rel_path = os.path.relpath(root, NUXT_OUTPUT_DIR)
        dest_folder = DATA_DIR / rel_path
        dest_folder.mkdir(exist_ok=True)

        for file in files:
            src_file = Path(root) / file
            
            # INTELLIGENT FILTERING
            ignore_conditions = [
                file.endswith(".br"),
                file.endswith(".map"),
                file.startswith(".") or file == "Thumbs.db",
                "meta" in rel_path.split(os.sep),
                (not file.endswith(".gz")) and (Path(root) / f"{file}.gz").exists()
            ]

            if any(ignore_conditions):
                print(f"  -> Ignored : {file}")
                continue
            
            # D. Copy the file (either it's a .gz or a native asset like .png/.woff2)
            dest_file = dest_folder / file
            shutil.copy2(src_file, dest_file)
            
            total_size += dest_file.stat().st_size
            file_count += 1
            # print(f"   ✅ Copied : {file}")

    # Convert to MB for display
    size_mb = total_size / (1024 * 1024)
    print(f"Done! {file_count} files copied to '/data'.")
    print(f"Total size: {size_mb:.2f} MB")
    print("--------------------------------------------------\n")

copy_web_assets() # force copy at start because dumb platformio executes the script after building the littlefs image

# Run the script before creating the LittleFS image
# env.AddPreAction("buildfs", copy_web_assets)
# env.AddPreAction("uploadfs", copy_web_assets)
# env.AddPreAction(os.path.join("$BUILD_DIR", "littlefs.bin"), copy_web_assets)