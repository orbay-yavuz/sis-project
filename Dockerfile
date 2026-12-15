# ---------- Stage 1: build ----------
FROM ubuntu:24.04 AS build

RUN apt-get update \
 && apt-get install -y --no-install-recommends \
      build-essential cmake pkg-config libpqxx-dev libpq-dev \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY CMakeLists.txt ./
COPY include ./include
COPY src ./src

RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
 && cmake --build build -j"$(nproc)"

# ---------- Optional stage: tests (docker build --target test) ----------
# Not part of the runtime image; used by scripts/test.sh.
FROM build AS test

RUN apt-get update \
 && apt-get install -y --no-install-recommends libgtest-dev \
 && rm -rf /var/lib/apt/lists/*

COPY tests ./tests
COPY sql ./sql
RUN cmake -S . -B build-tests -DSIS_BUILD_TESTS=ON \
 && cmake --build build-tests -j"$(nproc)"

WORKDIR /src/build-tests
CMD ["ctest", "--output-on-failure"]

# ---------- Stage 2: runtime ----------
FROM ubuntu:24.04 AS runtime

LABEL org.opencontainers.image.title="sis-project-app" \
      org.opencontainers.image.description="Student Information System CLI (C++ / PostgreSQL)" \
      org.opencontainers.image.source="https://github.com/orbay-yavuz/sis-project"

# Only the runtime library is needed, no compiler
RUN apt-get update \
 && apt-get install -y --no-install-recommends libpqxx-7.8t64 \
 && rm -rf /var/lib/apt/lists/* \
 && useradd --system --no-create-home --shell /usr/sbin/nologin sis

COPY --from=build /src/build/sis /usr/local/bin/sis

USER sis
ENTRYPOINT ["sis"]
CMD ["help"]
