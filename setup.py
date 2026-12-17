import sys
from setuptools import setup, Extension
from setuptools.command.build_ext import build_ext
class OQubitBuildExt(build_ext):
    def initialize_options(self):
        super().initialize_options()
        if sys.platform == "win32":
            self.compiler = "mingw32"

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
        "src/algorithm.c"
    ],
    include_dirs=["include"],
)
setup(
    ext_modules=[extension],
    cmdclass={
        "build_ext": OQubitBuildExt,
    },
)