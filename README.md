# Learning Modern C

Notes from following [Gustedt (2025)](https://inria.hal.science/hal-02383654)
Modern C.

For reference, see also:
- [C language reference](https://en.cppreference.com/w/c/language.html)
- [C Standard Library headers](https://en.cppreference.com/w/c/header.html)
- [C Standard drafts](https://www.open-std.org/jtc1/sc22/wg14/www/projects#9899)
  e.g. [n3220](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3220.pdf) for C23

Consider looking into your OS' ways of providing C compilers.

Cross-platform with VSCode

- [C/C++ for VSCode](https://code.visualstudio.com/docs/languages/cpp)
- set `clang_format_fallbackStyle` to `{ BasedOnStyle: Google, IndentWidth: 4, ColumnLimit: 80 }`

Cross-platform with conda:

- `micromamba env create -n modernc -c conda-forge gcc`

Windows:

- [Build Tools for Visual Studio](https://visualstudio.microsoft.com/downloads/)
  should install the command-line tools without full Visual Studio
- [Visual Studio Community](https://visualstudio.microsoft.com/downloads/) for
  the full IDE

MacOS:

- [Apple Developer Tools](https://developer.apple.com/xcode/) should install
  XCode and command line tools

Linux with VSCode needed wrangling to get intellisense working with C23:

`.vscode/settings.json`:

```json
{
  "C_Cpp.intelliSenseEngine": "disabled",
  "clangd.path": "/usr/bin/clangd-20",
  "clangd.arguments": [
    "--compile-commands-dir=${workspaceFolder}",
    "--query-driver=/path/to/micromamba/envs/modernc/bin/gcc"
  ],
  "clangd.fallbackFlags": ["-std=c23"]
}
```

`.vscode/c_cpp_properties.json`:

```json
{
  "configurations": [
    {
      "name": "Linux",
      "includePath": ["${workspaceFolder}/**"],
      "defines": ["__STDC_VERSION__=202311L"],
      "compilerPath": "/path/to/micromamba/envs/modernc/bin/gcc",
      "cStandard": "c23",
      "cppStandard": "c++17",
      "intelliSenseMode": "gcc-x64",
      "compilerArgs": ["-std=c23"]
    }
  ],
  "version": 4
}
```

`.clangd`:

```
CompileFlags:
  Add:
    - "-std=c23"
    - "-Wall"
  Compiler: /path/to/micromamba/envs/modernc/bin/gcc
```

`compile_commands.json`:

```json
[
  {
    "directory": "./02_acquaintance",
    "command": "/path/to/micromamba/envs/modernc/bin/gcc -std=c23 -Wall -c heron.c",
    "file": "heron.c"
  }
]
```

## Notes on distribution and dependencies

Look into:
- [meson](https://mesonbuild.com/Tutorial.html) and WrapDB
- [conan](https://docs.conan.io/2/) - client-server, package/recipe/binaries
- cmake (`find_package`, pkg-config)
- [nix](https://nix.dev/tutorials/first-steps/)
- SCons, make

Consider
- binary distribution (multi-arch build + release)
- static v dynamic linking
- API/ABI consistency


## Extensions

- https://docs.python.org/3/extending/extending.html
- http://adv-r.had.co.nz/C-interface.html
- https://github.com/hadley/r-internals/blob/master/vectors.md
- https://cran.r-project.org/doc/manuals/r-release/R-ints.html
