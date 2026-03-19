[private]
default:
    @just --list --unsorted


set shell := ["bash", "-cu"]

host := "root@hofi-rpi-super.local"
port := "2222"
path := "/usr/share/uuid-printer/"

run:
    #!/bin/bash
    # docker compose up --build --force-recreate -d
    docker compose up --build --force-recreate --remove-orphans

rsync:
    #!/bin/bash
    rsync -avz \
        --delete \
        --exclude '.git' \
        -e "ssh -p {{port}}" \
        ./ {{host}}:{{path}}/
