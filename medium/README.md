# Medium - Government Secrets

## Description
During the same operation, we also found this old custom ICS service running without any authentication. Their FTP server was unsecured as well so we grabbed the binary and source code. The intended functionality seems to be outdated, but maybe you can still exploit the system to gain useful information.

The service is running on `ctf.kybernaaskel.ee:2337`.
The flag is located in `/flag.txt` and follows the format `KTMTY{...}`.

## Intended solution
`read(0, ip, sizeof(ip)*sizeof(ip))` incorrectly calculates how many bytes should be read, which can be
used to overflow the `ip` buffer. Due to the binary being compiled with PIE, we need to leak an address
(preferably a libc one to use the `ret2libc` technique). This can be done by sending exactly `5*8` characters
as the IP and reading the extra characters that get printed when `check_status` fails. Then by finding the
required gadgets in `libc`, a ROP chain can be used to gain a shell.

There is a `solve.py` script as well. To test it against a remote target, change the
IP and PORT variables in the code and run it with `python solve.py REMOTE`.

## Flag
`KTMTY{4zVbgmMI20DzXW3MFGMj1dz0}`

## What is given to the players
The `dist/` folder.

## How to deploy the challenge
Use the `docker-compose.yaml` in `instance/`.
