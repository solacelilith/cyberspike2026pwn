FROM ubuntu:26.04@sha256:19fcd1bf268f02b60aca3bd30bd8a6d9a11759a430e32921833e65f16d87348a AS build

RUN apt-get update && \
    apt-get install -y --no-install-recommends build-essential

COPY main.c /build/main.c
RUN gcc /build/main.c -o /build/challenge -fno-stack-protector

FROM ubuntu:26.04@sha256:19fcd1bf268f02b60aca3bd30bd8a6d9a11759a430e32921833e65f16d87348a AS jail

RUN apt-get update && \
    apt-get install -y --no-install-recommends socat

RUN groupadd --gid 1001 ctf && \
    useradd --uid 1001 --gid ctf --no-create-home ctf

COPY flag.txt /flag.txt
COPY --from=build /build/challenge /chall/challenge

RUN chmod 0444 /flag.txt && \
    chmod -R a-w /chall

USER ctf
WORKDIR /chall

EXPOSE 2337
ENTRYPOINT ["socat", "TCP-LISTEN:2337,reuseaddr,fork", "EXEC:/chall/challenge"]