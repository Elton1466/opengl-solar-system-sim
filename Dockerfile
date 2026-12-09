# Stage 1: Build binary and verify unit tests with CTest
FROM ubuntu:24.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    freeglut3-dev \
    libglu1-mesa-dev \
    libgl1-mesa-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY CMakeLists.txt ./
COPY include ./include
COPY src ./src
COPY tests ./tests
COPY assets ./assets

RUN cmake -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON \
    && cmake --build build -j \
    && ctest --test-dir build --output-on-failure

# Stage 2: Minimal non-root runtime image (no compiler/CMake shipped)
FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    libglut3.12 \
    libglu1-mesa \
    libgl1 \
    && rm -rf /var/lib/apt/lists/* \
    && useradd --create-home --shell /bin/bash appuser

WORKDIR /app
COPY --from=builder /src/build/solar_system_sim ./solar_system_sim
COPY --from=builder /src/assets ./assets
RUN chown -R appuser:appuser /app

USER appuser

ENTRYPOINT ["./solar_system_sim"]
CMD ["--verify-assets"]
