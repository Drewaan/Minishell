
# 42 Minishell Project

![Language](https://img.shields.io/badge/Language-C-blue.svg)
![School](https://img.shields.io/badge/School-42%20Network-black.svg)

A custom UNIX shell (minishell) written in C, inspired by `bash`. This project is part of the 42 curriculum and implements command parsing, execution, pipes, I/O redirection, and environment variables.

## 📖 About This Project

**Minishell** is one of the most challenging and rewarding projects at 42. The objective is to create a lightweight, functional UNIX shell from scratch in C. This involves managing processes, parsing complex user input, handling signals, and replicating many of `bash`'s core functionalities.

This project demonstrates a deep understanding of:
* Process management (`fork`, `execve`, `wait`)
* File descriptor manipulation (I/O redirection)
* Inter-process communication (pipes)
* Signal handling (`SIGINT`, `SIGQUIT`)
* Memory management
* Input parsing and tokenization

## 🚀 Core Features

* **Interactive Prompt:** Displays a prompt and waits for user input.
* **Command Parsing:** Correctly parses commands, arguments, and special operators.
* **Command Execution:** Finds and executes system binaries (e.g., `ls`, `grep`) using the `$PATH` variable.
* **Pipes (`|`):** Supports multiple pipes (e.g., `cat file | grep "word" | wc -l`).
* **I/O Redirection:**

    * `<`: Redirects standard input.
    * `>`: Redirects standard output (truncates file).
    * `>>`: Appends standard output.
* **Environment Variables:** Handles expansion of variables (e.g., `$USER`, `$HOME`) and the exit status (`$?`).
* **Built-in Commands:**

    * `echo` (with `-n` option)
    * `cd` (with relative or absolute paths)
    * `pwd`
    * `export` (for managing environment variables)
    * `unset`
    * `env`
    * `exit`
* **Signal Handling:**

    * `Ctrl-C` (`SIGINT`): Displays a new prompt without exiting the shell.
    * `Ctrl-D` (`EOF`): Exits the shell.
    * `Ctrl-\` (`SIGQUIT`): Does nothing.

## ⚙️ How to Use

### 1. Compilation

Clone the repository and compile the project using the provided `Makefile`.

```bash
# Clone this repository
git clone git@github.com:Drewaan/Minishell.git

# Go into the directory
cd minishell

# Compile the project
make
