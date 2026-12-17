import os
import sys
from setuptools import setup, Extension
from setuptools.command.build_ext import build_ext
class OQubitBuildExt(build_ext):
    def build_extensions(self):
        if sys.platform == "win32":
            os.environ["CC"] = "clang"
            os.environ["CXX"] = "clang++"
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
)
setup(
    ext_modules=[extension],
    cmdclass={
        "build_ext": OQubitBuildExt,
    },
)