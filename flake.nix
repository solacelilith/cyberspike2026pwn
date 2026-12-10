{
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs";
    pwndbg = {
      url = "github:pwndbg/pwndbg";
      inputs.nixpkgs.follows = "nixpkgs";
    };
  };

  outputs =
    { nixpkgs, pwndbg, ... }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };
    in
    {
      # nix develop
      devShells.${system}.default = pkgs.mkShell {
        packages = [
          pkgs.python314
          pkgs.python314Packages.pwntools
          pkgs.pwntools
          pkgs.gcc-arm-embedded
          pkgs.nmap
          pkgs.gdb
          pwndbg.packages.${system}.pwndbg
        ];

        shellHook = ''
        '';
      };
    };
}