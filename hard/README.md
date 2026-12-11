# Hard - Secure Badge Reader

## Description
We managed to dump the firmware for this simple physical access control device. We found that by slightly lifting the plastic shell, we could connect to the UART pins. It seems to just provide a way for technicians to check whether an ID is valid, but maybe *you* could use it for more. We set up a virtualised instance running on `ctf.kybernaaskel.ee:3337` for you to validate with.

The flag is stored in RAM as the admin's ID (tag 0) and follows the format `KTMTY{...}`.

Setting up QEMU-gdb-pwntools integration:

```python
from pwn import *

# Replace with whatever terminal emulator you use
context.terminal = ["alacritty", "-e", "sh", "-c"]
context.gdb_binary = "gdb"
context.arch = "arm"
context.bits = 32

exe = context.binary = ELF("src/kernel.elf", checksec=False)

gdbscript = f"""
set architecture arm
target remote localhost:1234
symbol-file {exe.path}
continue
""".format(**locals())

qemu_cmd = [
    "qemu-system-arm",
    "-M", "virt",
    "-cpu", "cortex-a15",
    "-kernel", exe.path,
    "-nographic",
    "-monitor", "none",
    "-s", "-S"
]
io = process(qemu_cmd)
sleep(0.5)

script_path = "/tmp/gdbscript"
with open(script_path, "w") as f:
    f.write(gdbscript + "\n")
gdb_cmd = f"{context.gdb_binary} {exe.path} -x {script_path}"
run_in_new_terminal(gdb_cmd)

io.interactive()
```

## Intended solution
`check_id` converts the length field in the TLV element into a `int16_t` and uses it like that for
the out-of-bounds check (`if (length > MAX_ID_DATA_LEN) {`). The length field in the ID struct is a
`uint16_t` however and is used as a `size_t` in `len = hex_to_bytes(data_hex, data, length)`.
This allows us to set the size field as `-1` (`0xffff` as a `uint16_t`) and overflow the allocated buffer.
We can overwrite the return address like this and write our own shellcode. Since this is bare-metal
firmware without any of the extra security features enabled then there is no inherent ASLR or NX protection
and we can just jump to the shellcode we put on the stack.

There is a `solve.py` script as well. To test it against a remote target, change the
IP and PORT variables in the code and run it with `python solve.py REMOTE`.

## Flag
`KTMTY{81ytRrJlxhe4dCzy54DIMbUo}`

The binary contains `KTMTY{fakeflagfakeflagfakeflag}` which is replaced with the actual flag
before running it in `instance/Dockerfile`.

## What is given to the players
The `dist/` folder.

## How to deploy the challenge
Use the `docker-compose.yaml` in `instance/`.
