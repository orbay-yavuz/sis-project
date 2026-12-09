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

start_db() {
  if container_running "${DB_CONTAINER}"; then
    log_info "Database container '${DB_CONTAINER}' is already running"
  elif container_exists "${DB_CONTAINER}"; then
    docker start "${DB_CONTAINER}" > /dev/null
    log_info "Database container '${DB_CONTAINER}' restarted"
  else
    # postgres 18+ stores data under /var/lib/postgresql/<version>/docker,
    # so the volume is mounted at /var/lib/postgresql (not .../data).
    docker run -d \
      --name "${DB_CONTAINER}" \
      --network "${NETWORK_NAME}" \
      --env-file "${ENV_FILE}" \
      -v "${VOLUME_NAME}:/var/lib/postgresql" \
      -v "${PROJECT_ROOT}/sql:/docker-entrypoint-initdb.d:ro" \
      "${DB_IMAGE}" > /dev/null
    log_info "Database container '${DB_CONTAINER}' created"
  fi
}

wait_for_db() {
  local timeout="${DB_WAIT_TIMEOUT:-60}"
  local elapsed=0
  log_info "Waiting for PostgreSQL to accept connections (timeout ${timeout}s)..."
  # -h 127.0.0.1 forces a TCP check: during first-time init the image runs a
  # temporary server on the unix socket only, which must not count as ready.
  until docker exec "${DB_CONTAINER}" \
      pg_isready -h 127.0.0.1 -U "${POSTGRES_USER}" -d "${POSTGRES_DB}" > /dev/null 2>&1; do
    if (( elapsed >= timeout )); then
      die "PostgreSQL was not ready after ${timeout}s (check: docker logs ${DB_CONTAINER})"
    fi
    sleep 1
    elapsed=$(( elapsed + 1 ))
  done
  log_info "PostgreSQL is ready (${elapsed}s)"
}

build_app_image() {
  log_info "Building application image '${APP_IMAGE}:${APP_TAG}' (first build may take a few minutes)..."
  docker build --quiet -t "${APP_IMAGE}:${APP_TAG}" "${PROJECT_ROOT}" > /dev/null
  log_info "Application image is up to date"
}

run_app_check() {
  local version
  version="$(docker run --rm --network "${NETWORK_NAME}" --env-file "${ENV_FILE}" \
    "${APP_IMAGE}:${APP_TAG}" --version)"
  log_info "Application container works on '${NETWORK_NAME}': ${version}"
}

main() {
  log_info "Starting SIS environment..."
  load_env
  require_env POSTGRES_USER POSTGRES_PASSWORD POSTGRES_DB \
              DB_IMAGE DB_CONTAINER NETWORK_NAME VOLUME_NAME \
              APP_IMAGE APP_TAG
  require_docker

  ensure_network
  ensure_volume
  start_db
  wait_for_db
  build_app_image
  run_app_check
  log_info "SIS environment is ready. Try: ./sis list"
}

main "$@"
