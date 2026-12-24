from pathlib import Path

folder = Path("tests")

# Files directly inside the directory
files = [p for p in folder.iterdir() if p.is_file()]

# Files inside it and all subdirectories
all_files = [p for p in folder.rglob("*") if p.is_file()]

for path in all_files:
    if path.suffix in (".ll", ".exe", ".asm"):
        print("Deleting file: " + str(path) + "...")
        path.unlink()