FROM ubuntu:26.04@sha256:19fcd1bf268f02b60aca3bd30bd8a6d9a11759a430e32921833e65f16d87348a AS build

RUN apt-get update && \
    apt-get install -y --no-install-recommends gcc-arm-none-eabi libnewlib-arm-none-eabi

WORKDIR /build
COPY . .
RUN arm-none-eabi-as -mcpu=cortex-a15 boot.s -o boot.o && \
    arm-none-eabi-gcc -mcpu=cortex-a15 -nostartfiles -ffreestanding -T linker.ld -I libfdt \
        kernel.c command.c hex.c id.c pl011.c libfdt/fdt.c libfdt/fdt_ro.c libfdt/fdt_strerror.c -o kernel.elf

FROM ubuntu:26.04@sha256:19fcd1bf268f02b60aca3bd30bd8a6d9a11759a430e32921833e65f16d87348a AS jail

RUN apt-get update && \
    apt-get install -y --no-install-recommends socat qemu-system-arm ipxe-qemu

RUN groupadd --gid 1001 ctf && \
    useradd --uid 1001 --gid ctf --no-create-home ctf

COPY --from=build /build/kernel.elf /chall/kernel.elf

RUN chmod -R a-w /chall

USER ctf
WORKDIR /chall

EXPOSE 3337
ENTRYPOINT ["socat", "TCP-LISTEN:3337,reuseaddr,fork", "EXEC:qemu-system-arm -M virt -cpu cortex-a15 -kernel kernel.elf -nographic -monitor none"]