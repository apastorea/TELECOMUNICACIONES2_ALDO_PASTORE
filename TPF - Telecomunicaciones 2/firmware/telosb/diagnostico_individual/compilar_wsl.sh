#!/usr/bin/env bash
set -euo pipefail

mode="${1:-build}"
node_id="${2:-1}"
port="${3:-/dev/ttyUSB0}"
script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
stage_dir="${TPF_TELOSB_BUILD_DIR:-${HOME}/.cache/tpf-teleco2/diagnostico_individual}"
riotbase="${RIOTBASE:-${HOME}/RIOT}"
toolchain_dir="${MSP430_TOOLCHAIN_DIR:-/opt/msp430-gcc/bin}"

usage() {
    cat <<'EOF'
Uso:
  bash compilar_wsl.sh build NODE_ID
  bash compilar_wsl.sh flash NODE_ID /dev/ttyUSBn
  bash compilar_wsl.sh term  NODE_ID /dev/ttyUSBn

NODE_ID debe estar entre 1 y 4. El modo flash compila antes de grabar.
EOF
}

if [[ ! "${node_id}" =~ ^[1-4]$ ]]; then
    echo "Error: NODE_ID debe estar entre 1 y 4." >&2
    usage >&2
    exit 2
fi

if [[ ! -d "${riotbase}" ]]; then
    echo "Error: no existe RIOTBASE=${riotbase}." >&2
    exit 3
fi

if [[ ! -x "${toolchain_dir}/msp430-elf-gcc" ]]; then
    echo "Error: no se encontro ${toolchain_dir}/msp430-elf-gcc." >&2
    exit 4
fi

mkdir -p "${stage_dir}"
install -m 0644 "${script_dir}/Makefile" "${stage_dir}/Makefile"
install -m 0644 "${script_dir}/main.c" "${stage_dir}/main.c"

export PATH="${toolchain_dir}:${PATH}"
make_args=("NODE_ID=${node_id}" "RIOTBASE=${riotbase}" "BOARD=telosb" "BAUD=19200")

echo "TPF TelosB: modo=${mode} NODE_ID=${node_id}"
echo "Directorio temporal sin espacios: ${stage_dir}"

case "${mode}" in
    build)
        make -C "${stage_dir}" clean all "${make_args[@]}"
        ;;
    flash)
        if [[ ! -e "${port}" ]]; then
            echo "Error: no existe el puerto ${port}." >&2
            exit 5
        fi
        make -C "${stage_dir}" clean all "${make_args[@]}"
        make -C "${stage_dir}" flash "${make_args[@]}" "PORT=${port}"
        ;;
    term)
        if [[ ! -e "${port}" ]]; then
            echo "Error: no existe el puerto ${port}." >&2
            exit 5
        fi
        make -C "${stage_dir}" term "${make_args[@]}" "PORT=${port}"
        ;;
    *)
        echo "Error: modo desconocido '${mode}'." >&2
        usage >&2
        exit 2
        ;;
esac
