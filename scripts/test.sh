#!/usr/bin/env bash
# test.sh - build the test image and run all unit + integration tests
# against the running PostgreSQL container (on the private network).
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=lib.sh
source "${SCRIPT_DIR}/lib.sh"

on_exit() {
  local code=$?
  if [[ ${code} -ne 0 ]]; then
    log_error "test.sh failed (exit code ${code})"
  fi
}
trap on_exit EXIT

readonly TEST_IMAGE="sis-project-tests:local"

main() {
  load_env
  require_env DB_CONTAINER NETWORK_NAME
  require_docker
  container_running "${DB_CONTAINER}" \
    || die "Database container '${DB_CONTAINER}' is not running. Run ./scripts/start.sh first."

  log_info "Building test image '${TEST_IMAGE}'..."
  docker build --quiet --target test -t "${TEST_IMAGE}" "${PROJECT_ROOT}" > /dev/null

  log_info "Running tests..."
  docker run --rm --network "${NETWORK_NAME}" --env-file "${ENV_FILE}" \
    -e SIS_REQUIRE_DB=1 "${TEST_IMAGE}"
  log_info "All tests passed."
}

main "$@"
