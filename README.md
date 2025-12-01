
# Minishell

A simplified UNIX shell implemented in C

Minishell is a project from the 42 curriculum that consists of building a small, fully functional shell using C and low-level system calls.
The objective is to reproduce the core behavior of a UNIX shell while applying concepts such as processes, file descriptors, signals, pipes, environment variables, and command execution.

🚀 Features

Command execution with PATH resolution

Built-ins implemented:

echo

cd

pwd

export

unset

env

exit

Support for:

Quotes (' ' and " ")

Redirections (>, >>, <)

Pipes (cmd1 | cmd2)

Here-documents

Environment variable expansion ($VAR)

Proper handling of signals (SIGINT, SIGQUIT)

Error management following bash-like behavior

🛠️ Technical Overview

Minishell uses:

fork, execve and wait for process creation and management

dup2 and pipe for file descriptor routing and pipelines

readline for interactive input

A custom parser for tokenization, redirections and pipelines

An execution engine capable of running built-ins or external commands

🧱 Compilation

To compile the project, simply run:

make


This will generate the minishell executable.

🎯 Project Goals

Understand how a real shell works internally

Learn process creation and synchronization

Manipulate file descriptors and I/O redirections

Implement robust memory management and error handling
