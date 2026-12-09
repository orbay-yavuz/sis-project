#!/usr/bin/env bash
# status.sh - show the state of SIS containers, network, volume and image
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=lib.sh
source "${SCRIPT_DIR}/lib.sh"

section() { printf '\n== %s ==\n' "$1"; }

show_containers() {
  section "Containers"
  docker ps -a --filter "name=^${DB_CONTAINER}$" \
    --format 'table {{.Names}}\t{{.Status}}\t{{.Image}}'
}

show_database() {
  section "Database"
  if ! container_running "${DB_CONTAINER}"; then
    echo "not running"
  elif docker exec "${DB_CONTAINER}" pg_isready -h 127.0.0.1 \
         -U "${POSTGRES_USER}" -d "${POSTGRES_DB}" > /dev/null 2>&1; then
    echo "accepting connections"
  else
    echo "running, not ready yet"
  fi
}

show_network() {
  section "Network"
  if network_exists "${NETWORK_NAME}"; then
    docker network inspect "${NETWORK_NAME}" \
      --format '{{.Name}} (driver: {{.Driver}}, attached containers: {{len .Containers}})'
  else
    echo "${NETWORK_NAME}: missing"
  fi
}

show_volume() {
  section "Volume"
  if volume_exists "${VOLUME_NAME}"; then
    docker volume inspect "${VOLUME_NAME}" --format '{{.Name}} (mountpoint: {{.Mountpoint}})'
  else
    echo "${VOLUME_NAME}: missing"
  fi
}

show_image() {
  section "Application image"
  if docker image inspect "${APP_IMAGE}:${APP_TAG}" > /dev/null 2>&1; then
    docker image inspect "${APP_IMAGE}:${APP_TAG}" \
      --format "${APP_IMAGE}:${APP_TAG} (created: {{.Created}})"
  else
    echo "${APP_IMAGE}:${APP_TAG}: not built"
  fi
}

main() {
  load_env
  require_env POSTGRES_USER POSTGRES_DB DB_CONTAINER NETWORK_NAME VOLUME_NAME APP_IMAGE APP_TAG
  require_docker

  show_containers
  show_database
  show_network
  show_volume
  show_image
}

main "$@"
