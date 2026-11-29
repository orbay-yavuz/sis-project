#!/usr/bin/env bash
# lib.sh - shared helpers for SIS orchestration scripts (sourced, not executed)

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
readonly PROJECT_ROOT

log_info()  { printf '[INFO]  %s\n' "$*"; }
log_warn()  { printf '[WARN]  %s\n' "$*" >&2; }
log_error() { printf '[ERROR] %s\n' "$*" >&2; }

die() {
  log_error "$*"
  exit 1
}

load_env() {
  local env_file="${PROJECT_ROOT}/.env"
  [[ -f "${env_file}" ]] || die ".env not found. Copy .env.example to .env and edit it."
  set -a
  # shellcheck source=/dev/null
  source "${env_file}"
  set +a
}
