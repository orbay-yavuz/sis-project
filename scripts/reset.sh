#!/usr/bin/env bash
# reset.sh - remove containers, network AND the data volume (all data is deleted)
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=lib.sh
source "${SCRIPT_DIR}/lib.sh"

on_exit() {
  local code=$?
  if [[ ${code} -ne 0 ]]; then
    log_error "reset.sh failed (exit code ${code})"
  fi
}
trap on_exit EXIT

main() {
  load_env
  require_env VOLUME_NAME
  require_docker

  log_warn "Resetting SIS environment: all student data will be deleted."
  "${SCRIPT_DIR}/stop.sh"

  if volume_exists "${VOLUME_NAME}"; then
    docker volume rm "${VOLUME_NAME}" > /dev/null
    log_info "Volume '${VOLUME_NAME}' removed"
  else
    log_info "Volume '${VOLUME_NAME}' does not exist, skipping"
  fi
  log_info "Reset complete. Run ./scripts/start.sh to start from scratch."
}

main "$@"
