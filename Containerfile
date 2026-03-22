FROM docker.io/library/ubuntu:22.04

RUN apt-get update && apt-get install -y \
    clang \
    make \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY writer.cpp reader.cpp shared.h Makefile ./

RUN make

CMD ["/bin/bash"]
