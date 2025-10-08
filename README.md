# Simple Markdown Viewer Plasmoid

Renders a chosen file into a themed rectangle. View updates with the file.


## Building

```sh 
mkdir build
cd build
cmake ..
make && sudo make install
```

Unfortunately KDE's CMake definitions do not allow for a rootless installation, as this plasmoid contains a custom C++ extension...

## TODO

- [ ] Show configuration button when no file is chosen
- [ ] Figure out how to limit sizes correctly
- [ ] Consider rendering markdown to HTML and displaying that (like in Okular)
