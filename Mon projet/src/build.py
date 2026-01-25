import os
import subprocess
import sys

def build_project():
    source=[]
    for root,dirs,files in os.walk("."):
        for file in files:
            if files.endswith(".cpp"):sources.append(os.path.join(root,file))
            include_dirs=[
                "-I../include",
                "-I../libs/SDL3/include",
                "-I../libs/imgui",
                "-I../libs/imgui/backends"
            ] 
            if sys.platforme=="win32":libraries=["-lSDL3","-framework Cocoa"]
            elif sys.platform=="darwin":libraries=["-lSDL3","-framework Cocoa"]
            else:libraries=["-lSDL3","-ldl","-lpthread"]
            cmd=[
                "clang++",
                "-std-c++17",
                "-wall",
                "-g",
                *include_dirs,
                *sources,
                *libraries,
                "-o","sprites_animatior"
            ]
            print("compilation en cours...")
            result=subprocess.run(cmd)
            if result.returncode==0:
                print("build reussi:./sprite_animator")
                if _name_ =="_main_":build_project()