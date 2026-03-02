# morsecrypt

Morse encoding + prime-index character shuffling cipher (toy encryption).

## Build (Windows / MSVC)
```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
.\build\Debug\morsecrypt_demo.exe test
