# Student Information System (SIS)

A command-line Student Information System written in **C++**, storing data in **PostgreSQL**,
running in **Docker containers** orchestrated with **Bash scripts** (no Docker Compose).

> System Programming term project — Fenerbahçe University, Fall 2026

## Docker Hub
Application image: **[orbayyavuz/sis-project-app](https://hub.docker.com/r/orbayyavuz/sis-project-app)**

~~~bash
docker pull orbayyavuz/sis-project-app:latest
~~~

## Quick start
~~~bash
cp .env.example .env        # adjust values if needed
./scripts/start.sh          # network + volume + PostgreSQL + app image
./sis --version
./scripts/status.sh
./scripts/stop.sh           # containers and network removed, data kept
~~~

## Architecture
~~~
Host (Ubuntu)
 ├─ scripts/start.sh ─► network: sis-net (private bridge)
 │                      volume:  sis-pgdata
 │                      container: sis-db (postgres:latest)
 └─ ./sis <command>  ─► container: sis-app (C++ CLI, --rm) ──► sis-db:5432
~~~

## Scripts
| Script | Purpose |
|---|---|
| `scripts/start.sh` | Creates network and volume, starts PostgreSQL, waits with `pg_isready`, builds the app image (idempotent) |
| `scripts/stop.sh` | Stops and removes containers and network, keeps the data volume |
| `scripts/status.sh` | Shows containers, database readiness, network, volume and image |
| `scripts/push.sh [tag]` | Pushes the app image to Docker Hub |
| `./sis <command>` | Runs the CLI in a short-lived container on the private network |

## Features
- Add, list, update and delete student records (ID, name, surname, department, email) — *in progress*
- PostgreSQL access via `libpqxx` with transaction management
- Input validation, error handling and logging
- Unit and integration tests, GitHub Actions CI

## Documentation
- INSTALL.md — installation (coming soon)
- MANUAL.md — user manual (coming soon)

## License
MIT — see [LICENSE](LICENSE).
