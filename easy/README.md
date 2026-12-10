# Easy - Nuclear Encyclopedia

## Description
We found this old government training utility and spun it up again on `ctf.kybernaaskel.ee:1337`. In hindsight, exposing an old application like this to the internet might not have been the brightest idea...

The flag is located in `/flag.txt` and follows the format `KTMTY{...}`.

## Hint
What happens if you send more characters than intended? Can you influence what happens?

## Intended solution
The challenge uses `scanf("%s", option)` to read user input.
`scanf("%s", option)` however doesn't do any bounds checking, so it is possible to submit an arbitrary-length
input and overflow the buffer. The binary has been compiled without PIE nor stack canaries so no extra
leaks are required. By overwriting the return address we can jump to the win function and get the flag.
To actually trigger the return, the payload needs to start with `0` to use the exit command, or just
send the payload and then select `0`.

There is a `solve.py` script as well. To test it against a remote target, change the
IP and PORT variables in the code and run it with `python solve.py REMOTE`.

## Flag
`KTMTY{pdjUXvNZgnd8Fh5J2rvXCKax}`

## What is given to the players
The `dist/` folder.

## How to deploy the challenge
Use the `docker-compose.yaml` in `instance/`.

