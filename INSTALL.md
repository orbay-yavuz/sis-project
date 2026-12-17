# Installation Guide

## Requirements
| Tool | Version | Check |
|---|---|---|
| Linux (tested on Ubuntu 22.04 / 24.04) | — | `lsb_release -a` |
| Docker Engine | 20.10 or newer | `docker version` |
| Bash | 4 or newer | `bash --version` |
| Git | any recent | `git --version` |

Docker Compose is **not** required (and not used). Everything runs in containers,
so no compiler, CMake or PostgreSQL is needed on the host.

## 1. Install Docker (Ubuntu)
~~~bash
sudo apt-get update
sudo apt-get install -y ca-certificates curl
sudo install -m 0755 -d /etc/apt/keyrings
sudo curl -fsSL https://download.docker.com/linux/ubuntu/gpg -o /etc/apt/keyrings/docker.asc
sudo chmod a+r /etc/apt/keyrings/docker.asc
echo "deb [arch=$(dpkg --print-architecture) signed-by=/etc/apt/keyrings/docker.asc] https://download.docker.com/linux/ubuntu $(. /etc/os-release && echo "${UBUNTU_CODENAME:-$VERSION_CODENAME}") stable" \
  | sudo tee /etc/apt/sources.list.d/docker.list > /dev/null
sudo apt-get update
sudo apt-get install -y docker-ce docker-ce-cli containerd.io docker-buildx-plugin

# run docker without sudo (log out and back in afterwards)
sudo usermod -aG docker "$USER"
~~~
Verify: `docker run --rm hello-world`

## 2. Get the project
~~~bash
git clone https://github.com/orbay-yavuz/sis-project.git
cd sis-project
~~~

## 3. Configure
~~~bash
cp .env.example .env
~~~
Edit `.env` if needed (at least change `POSTGRES_PASSWORD`). `.env` is git-ignored.

| Variable | Default | Meaning |
|---|---|---|
| `POSTGRES_USER` / `POSTGRES_PASSWORD` / `POSTGRES_DB` | `sis_user` / `change_me` / `sis` | Database credentials |
| `DB_HOST` / `DB_PORT` | `sis-db` / `5432` | Where the app connects (container name on the private network) |
| `DB_IMAGE` | `postgres:latest` | PostgreSQL image |
| `DB_CONTAINER` | `sis-db` | Database container name |
| `NETWORK_NAME` | `sis-net` | Private bridge network |
| `VOLUME_NAME` | `sis-pgdata` | Named volume for database data |
| `DB_WAIT_TIMEOUT` | `60` | Seconds to wait for `pg_isready` |
| `APP_IMAGE` / `APP_TAG` | `orbayyavuz/sis-project-app` / `latest` | Application image |

## 4. Start
~~~bash
./scripts/start.sh
~~~
The first run downloads `postgres` and `ubuntu` images and compiles the app (a few minutes).
Running it again is safe (idempotent).

## 5. Verify
~~~bash
./scripts/status.sh
./sis --version
./scripts/test.sh      # 17 unit + integration tests
~~~

## Stopping and resetting
| Command | Containers | Network | Data volume |
|---|---|---|---|
| `./scripts/stop.sh` | removed | removed | **kept** |
| `./scripts/reset.sh` | removed | removed | **deleted** |

## Using the published image
The image is public on Docker Hub: https://hub.docker.com/r/orbayyavuz/sis-project-app
~~~bash
docker pull orbayyavuz/sis-project-app:v1.0
~~~

## Troubleshooting
| Problem | Solution |
|---|---|
| `permission denied ... docker.sock` | Add yourself to the `docker` group (step 1) and log in again, or run `newgrp docker` |
| `.env not found` | `cp .env.example .env` |
| `PostgreSQL was not ready after 60s` | Check `docker logs sis-db`; increase `DB_WAIT_TIMEOUT` |
| `Database container 'sis-db' is not running` | Run `./scripts/start.sh` first |
| Old data / broken schema | `./scripts/reset.sh` then `./scripts/start.sh` |
