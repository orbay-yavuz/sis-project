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

# Stops gracefully (SIGTERM, then SIGKILL after the timeout) and removes it.
remove_container() {
  local name="$1"
  if container_exists "${name}"; then
    docker stop "${name}" > /dev/null 2>&1 || true
    docker rm "${name}" > /dev/null
    log_info "Container '${name}' stopped and removed"
  else
    log_info "Container '${name}' does not exist, skipping"
  fi
}

remove_network() {
  if ! network_exists "${NETWORK_NAME}"; then
    log_info "Network '${NETWORK_NAME}' does not exist, skipping"
    return
  fi
  # Any leftover app containers still attached would block network removal.
  local attached
  attached="$(docker ps -aq --filter "network=${NETWORK_NAME}")"
  if [[ -n "${attached}" ]]; then
    # shellcheck disable=SC2086  # word splitting of container IDs is intended
    docker rm -f ${attached} > /dev/null
    log_info "Removed leftover containers attached to '${NETWORK_NAME}'"
  fi
  docker network rm "${NETWORK_NAME}" > /dev/null
  log_info "Network '${NETWORK_NAME}' removed"
}

main() {
  log_info "Stopping SIS environment..."
  load_env
  require_env DB_CONTAINER NETWORK_NAME VOLUME_NAME
  require_docker

  remove_container "${DB_CONTAINER}"
  remove_network
  log_info "SIS environment stopped. Data volume '${VOLUME_NAME}' is kept."
}

main "$@"
