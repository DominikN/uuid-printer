FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    gcc-arm-none-eabi \
    binutils-arm-none-eabi \
    make \
    cmake \
    ca-certificates \
    file \
    && rm -rf /var/lib/apt/lists/*

# COPY build.sh /helper/build.sh

# WORKDIR /helper
COPY /helper /helper
WORKDIR /helper

# CMD ["/helper/build.sh"]
CMD ["./build.sh"]