FROM ubuntu:26.04@sha256:19fcd1bf268f02b60aca3bd30bd8a6d9a11759a430e32921833e65f16d87348a AS jail

RUN apt-get update && \
    apt-get install -y --no-install-recommends socat qemu-system-arm ipxe-qemu

RUN groupadd --gid 1001 ctf && \
    useradd --uid 1001 --gid ctf --no-create-home ctf

COPY kernel.elf /chall/kernel.elf

RUN sed -i 's/KTMTY{fakeflagfakeflagfakeflag}/KTMTY{81ytRrJlxhe4dCzy54DIMbUo}/g' /chall/kernel.elf
RUN chmod -R a-w /chall

USER ctf
WORKDIR /chall

EXPOSE 3337
ENTRYPOINT ["socat", "TCP-LISTEN:3337,reuseaddr,fork", "EXEC:qemu-system-arm -M virt -cpu cortex-a15 -kernel kernel.elf -nographic -monitor none"]