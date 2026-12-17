#!/usr/bin/env bash
# push.sh - push the application image to Docker Hub
# Usage: ./scripts/push.sh [version-tag]   e.g. ./scripts/push.sh v1.0
#   Always pushes ${APP_IMAGE}:${APP_TAG}; with a version tag, also tags and pushes it.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=lib.sh
source "${SCRIPT_DIR}/lib.sh"

on_exit() {
  local code=$?
  if [[ ${code} -ne 0 ]]; then
    log_error "push.sh failed (exit code ${code}). Are you logged in? Run: docker login"
  fi
}
trap on_exit EXIT

main() {
  load_env
  require_env APP_IMAGE APP_TAG
  require_docker

  local version="${1:-}"
  local source_ref="${APP_IMAGE}:${APP_TAG}"

  docker image inspect "${source_ref}" > /dev/null 2>&1 \
    || die "Image '${source_ref}' not found. Run ./scripts/start.sh first."

  log_info "Pushing ${source_ref}..."
  docker push "${source_ref}"

  if [[ -n "${version}" ]]; then
    docker tag "${source_ref}" "${APP_IMAGE}:${version}"
    log_info "Pushing ${APP_IMAGE}:${version}..."
    docker push "${APP_IMAGE}:${version}"
  fi

  log_info "Done: https://hub.docker.com/r/${APP_IMAGE}"
}

main "$@"
