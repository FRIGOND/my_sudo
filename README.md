# my_sudo

The `sudo` command, rewritten in C: run a command as another user (root by default), after checking the password and the rights.
Epitech project, 1st year (Unix system programming), November-December 2026.

## Features

- Asks for the password of the user who runs it, **without showing it on the screen**, with 3 attempts.
- Checks the password against the hash stored in `/etc/shadow` (with `crypt`).
- Checks the rights in `/etc/sudoers`: by user name, by uid (`#1000`), by group name (`%wheel`) or by gid (`%#10`).
- Does not ask for a password when root runs it.
- `-u user`: run the command as another user.
- `-g group`: run the command with another main group.
- Then replaces itself with the command (`execvp`), with the right uid and gid.

```
usage: ./my_sudo -h
usage: ./my_sudo [-ug] [command [args ...]]
```

## Build and run

`my_sudo` must belong to root and have the **setuid** bit, like the real `sudo`.
Try it in a virtual machine or a container, not on your main system.

```sh
make
sudo chown root:root my_sudo
sudo chmod u+s my_sudo
./my_sudo whoami
./my_sudo -u some_user id
```

## What I learned

- How Linux stores users and groups: the fields of `/etc/passwd`, `/etc/group` and `/etc/shadow`, separated by `:`.
- How a password is checked without ever being stored in clear text: `crypt` with the salt from `/etc/shadow`.
- Changing identity with `setuid` and `setgid`, and why the order matters (the group first, while the program is still root).
- The setuid bit: why the program needs it, and why it must be careful with everything the user gives it.
- Turning off the echo of the terminal with `termios` (`tcgetattr`, `tcsetattr`), and checking it is a terminal with `isatty`.
- Running another program with `execvp`.
- Reading files line by line with `getline`, and freeing all the memory (checked with Valgrind).
