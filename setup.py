
import os
import sys

from setuptools import setup, Extension
from setuptools.command.build_ext import build_ext


class OQubitBuildExt(build_ext):
    def finalize_options(self):
        super().finalize_options()

        if sys.platform == "win32":
            self.compiler = "mingw32"

    def build_extensions(self):
        if sys.platform == "win32":
            compiler = self.compiler_obj

            compiler.set_executable("compiler", "clang")
            compiler.set_executable("compiler_so", "clang")
            compiler.set_executable("compiler_cxx", "clang++")
            compiler.set_executable("linker_so", "clang -shared")
            compiler.set_executable("archiver", "llvm-ar")

        super().build_extensions()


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
    language="c",
    extra_compile_args=["-std=c99"],
)

setup(
    ext_modules=[extension],
    cmdclass={
        "build_ext": OQubitBuildExt,
    },
)
