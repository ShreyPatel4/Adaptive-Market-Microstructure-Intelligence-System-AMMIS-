FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && \
    apt-get install -y --no-install-recommends \
        build-essential \
        clang \
        clang-tidy \
        cppcheck \
        cmake \
        ninja-build \
        python3 \
        python3-pip \
        git \
    && rm -rf /var/lib/apt/lists/*

RUN pip3 install --no-cache-dir conan

WORKDIR /workspace

CMD ["/bin/bash"]
