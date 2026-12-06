#!/usr/bin/env bash
# start.sh - bring up the SIS environment (idempotent: safe to run many times)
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

ensure_network() {
  if network_exists "${NETWORK_NAME}"; then
    log_info "Network '${NETWORK_NAME}' already exists"
  else
    docker network create --driver bridge "${NETWORK_NAME}" > /dev/null
    log_info "Network '${NETWORK_NAME}' created"
  fi
}

ensure_volume() {
  if volume_exists "${VOLUME_NAME}"; then
    log_info "Volume '${VOLUME_NAME}' already exists"
  else
    docker volume create "${VOLUME_NAME}" > /dev/null
    log_info "Volume '${VOLUME_NAME}' created"
  fi
}

main() {
  log_info "Starting SIS environment..."
  load_env
  require_env POSTGRES_USER POSTGRES_PASSWORD POSTGRES_DB \
              DB_IMAGE DB_CONTAINER NETWORK_NAME VOLUME_NAME
  require_docker

  ensure_network
  ensure_volume
  # TODO(#7): start PostgreSQL container and wait with pg_isready
  # TODO(#8): build application image
  log_info "SIS environment is ready."
}

main "$@"
