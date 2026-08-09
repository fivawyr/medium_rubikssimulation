# RUBIX_TERM
## Build (macOS)

```bash
brew install raylib cmake
cd rubix-terminal
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j
./rubix_term
```

## Steuerung

| Taste | Aktion |
|---|---|
| `A` `S` `D` `F` | L - D - U - F |
| `J` `K` `L` `Ö` | R - B - M - E |
| `+ Shift` | jeweilige Gegenrichtung (Prime) |
| Maus-Drag (links) / Pfeiltasten | Kamera um den Würfel orbiten |
| Mausrad | Zoom |
| `Leertaste` | Neuer Scramble (startet Timer) |
| `N` | Reset auf gelösten Zustand |
| `T` | Nächstes Theme |
| `Shift+R` | Voriges Theme |
| `Tab` | Profil-Panel ein/ausblenden |

