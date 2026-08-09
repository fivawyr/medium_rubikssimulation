## RUBIX_TERM
- small local rubix cube raylib project &rarr; own implementation and interpretation of [Ruwix](https://ruwix.com/online-puzzle-simulators/)
- Saves your solved cubes if you pressed Space (scrambles the cube) and shows your activity in your profile
### Build (macOS)

```bash
brew install raylib cmake
cd rubix-terminal
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j
./rubix_term
```

### Controls 

| Taste | Aktion |
|---|---|
| `A` `S` `D` `F` | L - D - U - F |
| `J` `K` `L` `Ö` | R - B - M - E |
| `+ Shift` | Opposite direction|
| Maus Drag (left) / Arrow Keys | Move the camera |
| Mouse Wheel | Zoom |
| `Space` | New Scramble (starts timer) |
| `N` | Reset the cube |
| `T` | Next Theme |
| `Shift+R` | Prev Theme |
| `Tab` | Profile toggle|

![Screenshot](resources/screenshot.png)
> A screenshot from the applikation 