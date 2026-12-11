{
  description = "JsonKit (jk) — a modular C++23 JSON inspector CLI";

  inputs = {
    nixpkgs.url = "https://channels.nixos.org/nixpkgs-unstable/nixexprs.tar.zst";
    mcpp.url = "github:mcpp-community/nix-mcpp";
    lexy = {
      url = "github:foonathan/lexy/1d76d658e5b1bc8ee3ce0f505d51ef6694183ac6";
      flake = false;
    };
    gsl = {
      url = "github:microsoft/GSL/34fc1fbabd64fa702013ec34322a1dca4923232f";
      flake = false;
    };
  };

  outputs =
    {
      self,
      nixpkgs,
      mcpp,
      lexy,
      gsl,
    }:
    let
      systems = [ "x86_64-linux" ];
    in
    {
      packages = nixpkgs.lib.genAttrs systems (
        system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
          mcppPkg = mcpp.packages.${system}.default;
          targetTriple = "x86_64-linux-gnu";
          toolchainFamily = "llvm";
          toolchainVersion = "23.1.3";
          version = "0.1.0";
          src = ./.;

          # Layer 1 (FOD): heavy toolchain & target base (~270 MB).
          # Only rebuilds when toolchainFamily/toolchainVersion/targetTriple changes.
          mcppToolchain = pkgs.stdenv.mkDerivation {
            pname = "mcpp-toolchain-${toolchainFamily}-${targetTriple}";
            version = toolchainVersion;
            dontUnpack = true;

            nativeBuildInputs = [
              mcppPkg
              pkgs.cacert
            ];

            SSL_CERT_FILE = "${pkgs.cacert}/etc/ssl/certs/ca-bundle.crt";

            outputHashMode = "recursive";
            outputHashAlgo = "sha256";
            # Update via: nix build .#default.mcppToolchain
            outputHash = "sha256-elF0aoEtqOcgMOrMNPaLzY+BgOY27klPMl82dC9Dezo=";

            buildPhase = ''
              export HOME="/build/mcpp-home"
              mkdir -p "$HOME"
              # disable fallbacks to mirror site like ghfast.top
              export XLINGS_MIRROR_FALLBACK="off"
              export XLINGS_ADAPTIVE_MIRROR="off"
              mcpp self config --mirror AUTO
              mcpp toolchain install ${toolchainFamily} ${toolchainVersion} --target ${targetTriple}

              # Export only the minimal deterministic set required for offline runs.
              mkdir -p "$out/mcpp/registry/data"
              cp "$HOME/.mcpp/config.toml" "$out/mcpp/"
              for f in .xlings-home .xlings.json abi.json; do
                cp "$HOME/.mcpp/registry/$f" "$out/mcpp/registry/"
              done
              cp -r "$HOME/.mcpp/registry/subos" "$out/mcpp/registry/"
              cp -r "$HOME/.mcpp/registry/data/xpkgs" "$out/mcpp/registry/data/"
              cp -r "$HOME/.mcpp/registry/data/xim-pkgindex" "$out/mcpp/registry/data/"

              find "$out/mcpp" -name "*.lock" -delete
              # Normalize ISO-8601 timestamps in metadata JSON files for deterministic FOD hashes.
              find "$out/mcpp" -maxdepth 4 -type f -name "*.json" -not -path "*/xpkgs/*" \
                -exec sed -i -E 's/[0-9]{4}-[0-9]{2}-[0-9]{2}T[0-9]{2}:[0-9]{2}:[0-9]{2}Z/1970-01-01T00:00:00Z/g' {} +
            '';

            dontInstall = true;
            dontFixup = true;
          };

          # Layer 2 (FOD): lightweight project dependencies delta (~10 MB).
          # Reuses mcppToolchain during fetch and exports only newly fetched
          # project deps & indices (no toolchain duplication, no /nix/store refs).
          mcppDeps = pkgs.stdenv.mkDerivation {
            pname = "jk-mcpp-deps";
            inherit version;
            src = pkgs.lib.fileset.toSource {
              root = ./.;
              fileset = pkgs.lib.fileset.unions [
                ./mcpp.toml
                ./mcpp.lock
              ];
            };

            nativeBuildInputs = [
              mcppPkg
              pkgs.cacert
            ];

            SSL_CERT_FILE = "${pkgs.cacert}/etc/ssl/certs/ca-bundle.crt";

            outputHashMode = "recursive";
            outputHashAlgo = "sha256";
            # Update via: nix build .#default.mcppDeps
            outputHash = "sha256-aC7WiuE2aI0oPfimrSZRP8wZMlGPISmpSPEhebLhfuU=";

            buildPhase = ''
              export HOME="/build/mcpp-home"
              mkdir -p "$HOME"
              cp -r "${mcppToolchain}/mcpp" "$HOME/.mcpp"
              chmod -R u+w "$HOME/.mcpp"

              # disable fallbacks to mirror site like ghfast.top
              export XLINGS_MIRROR_FALLBACK="off"
              export XLINGS_ADAPTIVE_MIRROR="off"
              mcpp fetch --target ${targetTriple} --locked

              mkdir -p "$out/mcpp"
              cp -r "$HOME/.mcpp/xpkgs" "$out/mcpp/xpkgs"
              cp -r "$HOME/.mcpp/indices" "$out/mcpp/indices"
              # Export any registry/data/xpkgs added beyond mcppToolchain (e.g. nlohmann-x-json).
              if [ -d "$HOME/.mcpp/registry/data/xpkgs" ]; then
                for pkg_dir in "$HOME/.mcpp/registry/data/xpkgs"/*; do
                  [ -e "$pkg_dir" ] || continue
                  base="$(basename "$pkg_dir")"
                  if [ ! -e "${mcppToolchain}/mcpp/registry/data/xpkgs/$base" ]; then
                    mkdir -p "$out/mcpp/registry/data/xpkgs"
                    cp -r "$pkg_dir" "$out/mcpp/registry/data/xpkgs/$base"
                  fi
                done
              fi
              find "$out/mcpp" -name "*.lock" -delete
			  # lock timestamps
              if [ -d "$out/mcpp/indices" ]; then
                find "$out/mcpp/indices" -maxdepth 3 -type f -name "*.json" \
                  -exec sed -i -E 's/[0-9]{4}-[0-9]{2}-[0-9]{2}T[0-9]{2}:[0-9]{2}:[0-9]{2}Z/1970-01-01T00:00:00Z/g' {} +
              fi
            '';

            dontInstall = true;
            dontFixup = true;
          };

          # Layer 3: offline project build combining mcppToolchain + mcppDeps.
          jk = pkgs.stdenv.mkDerivation {
            pname = "jk";
            inherit version src;

            nativeBuildInputs = [ mcppPkg ];

            MCPP_OFFLINE = "1";

            passthru = {
              inherit mcppToolchain mcppDeps;
            };

            configurePhase = ''
              runHook preConfigure

              rm -rf third_party/lexy third_party/GSL
              mkdir -p third_party
              ln -s "${lexy}" third_party/lexy
              ln -s "${gsl}" third_party/GSL

              export HOME="/build/mcpp-home"
              mkdir -p "$HOME"
              cp -r "${mcppToolchain}/mcpp" "$HOME/.mcpp"
              chmod -R u+w "$HOME/.mcpp"

              # Overlay project dependencies and indices onto the toolchain home.
              cp -rT "${mcppDeps}/mcpp" "$HOME/.mcpp"
              chmod -R u+w "$HOME/.mcpp"

              runHook postConfigure
            '';

            buildPhase = ''
              runHook preBuild

              mcpp pack --target ${targetTriple} --pkg-format dir --offline

              runHook postBuild
            '';

            installPhase = ''
              runHook preInstall

              dist_dir="target/dist/jk-${version}-${targetTriple}"
              if [ ! -x "$dist_dir/bin/jk" ]; then
                echo "error: failed to locate $dist_dir/bin/jk" >&2
                exit 1
              fi
              mkdir -p "$out"
              cp -r "$dist_dir/bin" "$out/"
              cp -r "$dist_dir/lib" "$out/"
              cp -r "$dist_dir/share" "$out/"

              runHook postInstall
            '';

            meta = {
              description = "A modular C++23 CLI tool for inspecting and formatting JSON files";
              license = pkgs.lib.licenses.bsd3;
              mainProgram = "jk";
              platforms = systems;
            };
          };
        in
        {
          inherit jk;
          default = jk;
        }
      );
    };
}
