FROM ubuntu:24.04
# cheatsheet: https://raw.githubusercontent.com/sangam14/dockercheatsheets/master/dockercheatsheet8.png
# https://encrypted-tbn2.gstatic.com/images?q=tbn:ANd9GcTBJS9FsH1NVOi95VWmXziT1Qxndc_0RCnTYB8tbH3oI0quD_5E

RUN apt update && apt install -y \
    sudo \
    systemd \
    build-essential \
    cmake \
    git \
    wget \
    curl \
    vim \
    libdlt-dev \
    dlt-daemon \
    dlt-tools \
    libspdlog-dev \
    && apt clean

RUN mkdir -p /home/ubuntu/workspace && \
    chown -R ubuntu:ubuntu /home/ubuntu

ENV HOME=/home/ubuntu
USER ubuntu

# make sure that dlt-daemon restart as current user
RUN dlt-daemon -d | true

RUN git clone https://github.com/gabime/spdlog.git /home/ubuntu/workspace/spdlog && \
    git clone https://github.com/COVESA/dlt-daemon.git /home/ubuntu/workspace/dlt-daemon

WORKDIR /home/ubuntu/workspace

CMD ["/usr/bin/bash"]
