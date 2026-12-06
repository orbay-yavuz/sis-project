#!/usr/bin/env bash
# lib.sh - shared helpers for SIS orchestration scripts (sourced, not executed)

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
readonly PROJECT_ROOT
readonly ENV_FILE="${PROJECT_ROOT}/.env"

# --- Logging -------------------------------------------------------------
log_info()  { printf '[INFO]  %s\n' "$*"; }
log_warn()  { printf '[WARN]  %s\n' "$*" >&2; }
log_error() { printf '[ERROR] %s\n' "$*" >&2; }

die() {
  log_error "$*"
  exit 1
}

# --- Configuration -------------------------------------------------------
load_env() {
  [[ -f "${ENV_FILE}" ]] || die ".env not found. Run: cp .env.example .env"
  set -a
  # shellcheck source=/dev/null
  source "${ENV_FILE}"
  set +a
}

# Fails if any of the given variable names is unset or empty.
require_env() {
  local var
  for var in "$@"; do
    [[ -n "${!var:-}" ]] || die "Required variable '${var}' is missing in .env"
  done
}
