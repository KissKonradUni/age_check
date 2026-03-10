# age_check

Small ANSI C project with two programs:

- get-age: reads a user birthdate from /etc/os-age/users and prints an age bracket
- set-age: writes or updates a user birthdate entry (must run as root)

## Data

Path:
`/etc/os-age/users`

Format:
`UID;YYYY-MM-DD`

Example:

`1000;2003-05-01`
`1001;2014-11-20`

## Age brackets

```sh
age < 13 -> 0
age 13 to 15 -> 1
age 16 to 17 -> 2
age >= 18 -> 3
```

Text output names from `get-age --text`:

```sh
child
teen_13_15
teen_16_17
adult
```

## Build

Requirements:

- make
- C compiler (cc)

Build:

```sh
make clean
make all
```

## Install

Use the installer script:
`./install.sh`

This script does the following:

- builds binaries
- installs `get-age` and `set-age` into `/usr/local/bin` by default
- creates `/etc/os-age` if missing
- creates `/etc/os-age/users` if missing
- enforces `0644` permissions on `/etc/os-age/users`

Custom install prefix:
`./install.sh --prefix /custom/prefix`

Note:

- if `sudo` is available, the script uses it for privileged steps
- if `sudo` is not available, run the script as root for system install

## Usage

Set a birthdate entry:

```sh
sudo set-age 1000 2003-05-01
```

Read current user bracket:

```sh
get-age
```

Read another user bracket:

```sh
get-age --uid 1000
```

Read bracket as text:

```sh
get-age --uid 1000 --text
```

## Resilience and error handling

The programs are defensive against common failures:

- missing `/etc/os-age/users`
- malformed lines in the users file
- invalid UID and date input
- file read or write errors
- permission problems for `set-age`

Behavior notes:

- `get-age` skips malformed lines and continues scanning
- `get-age` exits with an error when no entry exists for target UID
- `set-age` rewrites via a temporary file and then renames atomically

## Legal context

This project implements a minimal operating-system level age category provider intended to satisfy the requirements described in the California Digital Age Assurance Act (AB 1043).

The Act requires operating systems to provide a mechanism through which applications can determine a user’s age category (for example: under 13, 13–15, 16–17, or 18+).

This utility provides such a mechanism through a simple system-level interface. Applications may query the current user's age category via the `get-age` tool, which reads the age data stored by the system administrator.

Age information is stored locally and no identity verification is performed. The system relies on administrator-provided or user-declared birth date information.

This project is intended as a minimal technical demonstration of how an operating system could expose age category information to applications. It does not claim legal certification or guarantee compliance with any jurisdiction’s regulations.
