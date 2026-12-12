import os
import pyperclip

t = ""

Tfiles = [
    "main.cpp",
    "main.hpp",
    "assets.hpp",
    "screen.h",
    "screen.cpp",
    "renderHelper.hpp",
    "compile.bat",
    "battle.h",
    "battle.cpp",
    "battler.h",
    "battler.cpp",
    "lookup.hpp",
    "moves.hpp"
]

for root, dirs, files in os.walk("."):
    for file in files:
        if file in Tfiles:
            path = os.path.join(root, file)
            try:
                with open(path, "r", encoding="utf-8") as f:
                    t += f"{file}:" + f.read() + " "
            except Exception as e:
                print(f"Could not read {path}: {e}")



pyperclip.copy(t)
print("Done ffs", end ='\r')