{
  description = "C++ project development environment";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, flake-utils }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = import nixpkgs { inherit system; };
      in
      {
        devShells.default = pkgs.mkShell {
          buildInputs = with pkgs; [
            # Build tools
            cmake
            gnumake
            ninja

            # Compilers
            gcc
            clang

            # Debugging & analysis
            gdb
            valgrind
            clang-tools # clang-tidy, clang-format, etc.

            # Libraries
            pkg-config

            # X11 / graphics dependencies (needed by raylib)
            xorg.libX11
            xorg.libXrandr
            xorg.libXinerama
            xorg.libXcursor
            xorg.libXi
            xorg.libXext
            libGL
            mesa

            # Additional tools
            bear # generates compile_commands.json
          ];

          shellHook = ''
            echo "🔧 C++ development environment loaded"
            echo "  GCC:   $(g++ --version | head -1)"
            echo "  CMake: $(cmake --version | head -1)"
          '';
        };
      }
    );
}
