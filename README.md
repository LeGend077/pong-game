## Build (Linux)

### Linux
```bash
mkdir build
cd build
gcc ../main.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o pong
```

### Windows
```bash
mkdir build
cd build
cp ../win/lib/raylib.dll .
x86_64-w64-mingw32-gcc ../main.c -L../win/lib -I../win/include -lraylib -lopengl32 -lgdi32 -lwinmm -o pong.exe
```
