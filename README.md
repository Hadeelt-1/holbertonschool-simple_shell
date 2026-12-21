# Simple Shell

A simple UNIX command line interpreter written in C, built as a team project at Holberton School.
It reads commands from the user or from a file, finds them in the `PATH` and runs them, like `/bin/sh`.

## Requirements

- Ubuntu 20.04 LTS
- gcc with the flags `-Wall -Werror -Wextra -pedantic -std=gnu89`
- Code follows the Betty style

## Compilation

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

### Interactive mode

```sh
$ ./hsh
($) /bin/ls
hsh main.c shell.c
($) ls -l /tmp
($) exit
$
```

### Non-interactive mode

```sh
$ echo "/bin/ls" | ./hsh
hsh main.c shell.c
$ cat commands.txt | ./hsh
```

## Features

- Shows a prompt and waits for a command
- Runs commands with their full path (`/bin/ls`) or by name (`ls`) using the `PATH`
- Passes arguments to commands (`ls -l /tmp`)
- Prints an error when a command is not found, in the same format as `sh`
- Handles end of file (`Ctrl+D`)
- Does not call `fork` when the command does not exist

## Built-ins

| Command | Description |
|---------|-------------|
| `exit`  | Exits the shell |
| `env`   | Prints the current environment |

## Error output

When a command is not found, the shell prints the program name, the line number and the command:

```sh
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
```

## Manual

```sh
man ./man_1_simple_shell
```

## Authors

See the [AUTHORS](AUTHORS) file.
