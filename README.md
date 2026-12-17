# Student Information System (SIS)

[![CI](https://github.com/orbay-yavuz/sis-project/actions/workflows/ci.yml/badge.svg)](https://github.com/orbay-yavuz/sis-project/actions/workflows/ci.yml)

A command-line Student Information System written in **C++17**, storing data in **PostgreSQL**
via **libpqxx**, running in **Docker containers** orchestrated with **Bash scripts** (no Docker Compose).

> System Programming term project — Fenerbahçe University, Fall 2026 — Orbay Yavuz

## Docker Hub
Application image: **[orbayyavuz/sis-project-app](https://hub.docker.com/r/orbayyavuz/sis-project-app)**
~~~bash
docker pull orbayyavuz/sis-project-app:v1.0
~~~

## Quick start
~~~bash
cp .env.example .env
./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001
./scripts/stop.sh
~~~

## Documentation
- [INSTALL.md](INSTALL.md) — requirements, setup, configuration, troubleshooting
- [MANUAL.md](MANUAL.md) — commands, validation rules, exit codes, logs
- [Wiki](https://github.com/orbay-yavuz/sis-project/wiki) — weekly progress, architecture, demo script

## Architecture
~~~
Host (Ubuntu)
 ├─ scripts/start.sh ─► network: sis-net (private bridge, no published ports)
 │                      volume:  sis-pgdata (database data)
 │                      container: sis-db (postgres:latest)
 └─ ./sis <command>  ─► container: sis-app (C++ CLI, --rm) ──► sis-db:5432
~~~

| Layer | Files | Responsibility |
|---|---|---|
| CLI | `src/cli.cpp`, `src/main.cpp` | Parse commands and options, print results, exit codes |
| Validation | `src/validator.cpp` | id, text fields, email |
| Data access | `src/database.cpp` | `StudentRepository`: parameterized SQL, one transaction per operation |
| Logging | `src/logger.cpp` | Timestamped log file (`logs/sis.log`) |
| Schema | `sql/init.sql` | `students` table, applied on first start |

## Features
- CRUD for students (ID, name, surname, department, email)
- Transactions: commit on success, automatic rollback on error
- Input validation + database constraints (PK, UNIQUE email, CHECK id > 0)
- Error handling with clear messages and exit codes, logging to file
- 17 tests (11 unit, 6 integration incl. rollback), run with `./scripts/test.sh`
- GitHub Actions CI: shellcheck, build + tests against PostgreSQL, Docker image build
- Multi-stage Docker image (~30 MB), runs as a non-root user

## Scripts
| Script | Purpose |
|---|---|
| `scripts/start.sh` | Network, volume, PostgreSQL (`pg_isready` wait), app image — idempotent |
| `scripts/stop.sh` | Remove containers and network, keep data |
| `scripts/reset.sh` | Remove containers, network and data volume |
| `scripts/status.sh` | Show the state of all resources |
| `scripts/test.sh` | Run all tests in a container |
| `scripts/push.sh [tag]` | Push the app image to Docker Hub |

## Project layout
~~~
├── include/sis/        headers
├── src/                C++ sources
├── tests/              GoogleTest unit + integration tests
├── sql/init.sql        database schema
├── scripts/            Bash orchestration
├── sis                 CLI wrapper
├── Dockerfile          multi-stage build (build / test / runtime)
└── .github/workflows/  CI pipeline
~~~

## License
MIT — see [LICENSE](LICENSE).
