import os
import platform
import shlex
import subprocess
import sys
import sysconfig
from pathlib import Path
from setuptools import Extension, setup
from setuptools.command.build_ext import build_ext
class OQubitBuildExt(build_ext):
    def run(self):
        if sys.platform == "win32":
            for extension in self.extensions:
                self.build_extension(extension)
        else:
            super().run()
    def build_extension(self, ext):
        if sys.platform != "win32":
            return super().build_extension(ext)
        machine = platform.machine().lower()
        targets = {
            "amd64": "x86_64-pc-windows-msvc",
            "x86_64": "x86_64-pc-windows-msvc",
            "arm64": "aarch64-pc-windows-msvc",
            "aarch64": "aarch64-pc-windows-msvc",
        }
        if machine not in targets:
            raise RuntimeError(
                f"Unsupported Windows architecture: {machine}"
            )
        target = targets[machine]
        compiler = shlex.split(
            os.environ.get("CC", "clang")
        )
        if not any(arg.startswith("--target=") for arg in compiler):
            compiler.append(f"--target={target}")
        python_include = sysconfig.get_path("include")
        python_platinclude = sysconfig.get_path("platinclude")
        include_dirs = list(ext.include_dirs or [])
        for directory in (python_include, python_platinclude):
            if directory and directory not in include_dirs:
                include_dirs.append(directory)
        compile_args = shlex.split(
            os.environ.get("CFLAGS", "")
        )
        compile_args.extend(ext.extra_compile_args or [])
        if self.debug:
            compile_args.append("-g")
        else:
            compile_args.append("-O2")
        temp_dir = Path(self.build_temp)
        temp_dir.mkdir(parents=True, exist_ok=True)
        objects = []
        for index, source in enumerate(ext.sources):
            source_path = Path(source)
            object_path = temp_dir / (
                f"{index}_{source_path.stem}.obj"
            )
            command = (
                compiler
                + ["-std=c99"]
                + [f"-I{directory}" for directory in include_dirs]
                + [
                    f"-D{name}" if value is None
                    else f"-D{name}={value}"
                    for name, value in (ext.define_macros or [])
                ]
                + [f"-U{name}" for name in (ext.undef_macros or [])]
                + compile_args
                + ["-c", str(source_path), "-o", str(object_path)]
            )
            print("Compiling:", source)
            subprocess.run(command, check=True)
            objects.append(str(object_path))
        output_path = Path(self.get_ext_fullpath(ext.name))
        output_path.parent.mkdir(parents=True, exist_ok=True)
        python_lib = sysconfig.get_config_var("LIBRARY")
        if not python_lib or not python_lib.lower().endswith(".lib"):
            python_lib = (
                f"python{sys.version_info.major}"
                f"{sys.version_info.minor}.lib"
            )
        lib_dir = sysconfig.get_config_var("LIBDIR")
        if not lib_dir:
            lib_dir = str(Path(sys.prefix) / "libs")
        python_lib_path = Path(lib_dir) / python_lib
        if not python_lib_path.is_file():
            raise RuntimeError(
                f"Python import library not found: {python_lib_path}"
            )
        link_command = (
            compiler
            + ["-shared"]
            + objects
            + [str(obj) for obj in (ext.extra_objects or [])]
            + [f"-L{directory}" for directory in (ext.library_dirs or [])]
            + [str(python_lib_path)]
            + [f"-l{library}" for library in (ext.libraries or [])]
            + [f"-Wl,{arg}" for arg in (ext.extra_link_args or [])]
            + ["-o", str(output_path)]
        )
        print("Linking:", output_path)
        subprocess.run(link_command, check=True)
extension = Extension(
    name="oqubit",
    sources=[
        "bindings/Python/module.c",
        "src/gates.c",
        "src/matrix.c",
        "src/probabilities.c",
        "src/qubit.c",
        "src/statevector.c",
        "src/measure.c",
        "src/algorithm.c",
    ],
    include_dirs=["include"],
)


setup(
    ext_modules=[extension],
    cmdclass={
        "build_ext": OQubitBuildExt,
    },
)