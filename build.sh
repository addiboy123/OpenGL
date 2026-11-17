```bash
#!/bin/bash

set -e

# 1. Install dependencies through Conan
conan install . \
    --output-folder=build \
    --build=missing \
    -s build_type=Debug \
    -c tools.cmake.cmaketoolchain:generator=Ninja

# 2. Configure the project using CMake
cmake -S . -B build \
    -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake \
    -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    -G Ninja
# Make sure -DCMAKE_TOOLCHAIN_FILE is set to the correct path of the generated conan_toolchain.cmake file.
# 3. Build the executable
cmake --build build
```