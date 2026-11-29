#!/usr/bin/env bash
# start.sh - bring up the SIS environment
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=lib.sh
source "${SCRIPT_DIR}/lib.sh"

on_exit() {
  local code=$?
  if [[ ${code} -ne 0 ]]; then
    log_error "start.sh failed (exit code ${code})"
  fi
}
trap on_exit EXIT

main() {
  log_info "Starting SIS environment..."
  # TODO(#5): load_env
  # TODO(#6): create network and volume (idempotent)
  # TODO(#7): start PostgreSQL container and wait with pg_isready
  # TODO(#8): build application image
  log_info "SIS environment is ready."
}

main "$@"
