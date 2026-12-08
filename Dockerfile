FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    freeglut3-dev \
    libglu1-mesa-dev \
    libgl1-mesa-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY CMakeLists.txt Makefile ./
COPY include ./include
COPY src ./src
COPY assets ./assets

RUN cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j

CMD ["./build/solar_system_sim"]
