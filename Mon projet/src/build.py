import os
import subprocess
import sys

def build_project():
    source=[]
    for root, dirs, files in os.walk("."):
        for file in files:
            if file.endswith(".cpp"):
                  source.append(os.path.join(root,file))
    include_dirs=[
        "-I../include",
        "-I../libs/SDL3/include",
        "-I../libs/imgui",
        "-I../libs/imgui/backends"
    ] 
    if sys.platform=="win32":
          libraries=["-lSDL3","-framework Cocoa"]
    elif sys.platform=="darwin":
          libraries=["-lSDL3","-framework Cocoa"]
    else:
          libraries=["-lSDL3","-ldl","-lpthread"]
    cmd=[
        "clang++",
        "-std-c++17",
        "-Wall",
        "-g",
        *include_dirs,
        *source,
        *libraries,
        "-o","sprites_animatior"
    ]
    print("compilation en cours...")
    result=subprocess.run(cmd)
    if result.returncode==0:
        print("build reussi:./sprite_animator")
if __name__=="__main__":build_project()