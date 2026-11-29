# Student Information System (SIS)

A command-line Student Information System written in **C++**, storing data in **PostgreSQL**,
running in **Docker containers** orchestrated with **Bash scripts** (no Docker Compose).

> System Programming term project — Fenerbahçe University, Fall 2026

## Features (planned)
- Add, list, update and delete student records (ID, name, surname, department, email)
- PostgreSQL access via `libpqxx` with transaction management (commit/rollback)
- Input validation, error handling and logging
- Unit and integration tests, GitHub Actions CI

## Architecture
~~~
Host (Ubuntu)
 ├─ scripts/start.sh ─► network: sis-net (private bridge)
 │                      volume:  sis-pgdata
 │                      container: sis-db (postgres)
 └─ ./sis <command>  ─► container: sis-app (C++ CLI) ──► sis-db:5432
~~~

## Usage (planned)
~~~bash
./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001
./scripts/stop.sh
~~~

## Docker Hub
Application image: _coming soon_ — `orbayyavuz/sis-project-app`

## Documentation
- INSTALL.md — installation (coming soon)
- MANUAL.md — user manual (coming soon)

## License
MIT — see [LICENSE](LICENSE).
