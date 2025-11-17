# Build a demo app using meson (and GTK)


```sh
sudo apt install libgtk-3-dev

meson setup build
cd build/
meson compile
cd ..
cp mesondemo.desktop ~/.local/share/applications/
```
