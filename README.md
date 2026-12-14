# Diploma

## Instalation

Use git to install Diploma.

```bash
git clone https://github.com/VSidd976/Diploma.git
```

### Dependencies

* **C++ 20** or **later** compiler (e.g. GCC, Clang, MSVC)
* **CMake**

#### macOS instalation

```bash
brew install cmake
```

#### Linux (Ubuntu/Debian) instalation

```bash
sudo apt install build-essential cmake
```

#### Windows instalation

```pwsh
winget install Microsoft.VisualStudio.2026.Community
winget install Kitware.CMake
```

## Building

In root directory of project execute following commands.

### Unix

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Windows

```pwsh
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## Testing

### Important note

In order to test this project (run unit tests) you need to change `ENABLE_TESTING` option to `ON` in root `CMakeLists.txt` before configuring the project.

If you have built without this option, just run following commands in root directory to reconfigure and build the project with new option.

#### Unix

```bash
cmake -B build --fresh
cmake --build build
```

#### Windows

```pwsh
cmake -B build --fresh
cmake --build build --config Release
```

Build can take some time because `Catch2` (library used for unit tests) needs to be built, so be patient.

### Runing tests

In root directory of project execute following commands.

```bash
cd build
ctest
```
