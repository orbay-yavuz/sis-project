#!/usr/bin/env bash
# stop.sh - stop and remove SIS containers and network (data volume is kept)
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=lib.sh
source "${SCRIPT_DIR}/lib.sh"

on_exit() {
  local code=$?
  if [[ ${code} -ne 0 ]]; then
    log_error "stop.sh failed (exit code ${code})"
  fi
}
trap on_exit EXIT

main() {
  log_info "Stopping SIS environment..."
  # TODO(#10): stop and remove app and database containers (if they exist)
  # TODO(#10): remove the private network (if it exists)
  log_info "SIS environment stopped. Data volume is kept."
}

main "$@"
