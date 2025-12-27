
# pipex

`pipex` is a 42 School system programming project that reproduces the behavior of a Unix shell pipeline.

The goal is to understand how commands are executed, how processes communicate with each other, and how input/output redirections work at a low level.

---

## Project Goal

The program reproduces the following shell command:

```bash
< infile cmd1 | cmd2 > outfile
```

Which is equivalent to:

```bash
./pipex infile "cmd1" "cmd2" outfile
```

The project focuses on process creation, file descriptor manipulation, and inter-process communication using pipes.

---

## Core Concepts

This project revolves around several fundamental Unix concepts:

### Pipes

A pipe is a unidirectional communication channel that allows one process to send data to another.

- One end is used for writing
- The other end is used for reading
- Data written to the pipe by one process becomes the input of another

This is the same mechanism used by the shell when chaining commands with `|`.

---

### Processes

Each command is executed in its own **child process** created with `fork`.

- The parent process sets up the environment
- Child processes execute commands using `execve`
- File descriptors are duplicated using `dup2` to redirect input and output

Understanding this flow is essential to grasp how a shell works internally.

---

## Implementation Overview

The implementation follows these steps:

1. **File Handling**
   - Open the input file for reading
   - Open or create the output file for writing

2. **Pipe Creation**
   - A pipe is created to connect the output of the first command to the input of the second

3. **First Child Process**
   - Reads from the input file
   - Writes to the pipe
   - Executes the first command

4. **Second Child Process**
   - Reads from the pipe
   - Writes to the output file
   - Executes the second command

5. **Parent Process**
   - Closes unused file descriptors
   - Waits for child processes to finish

Each process only keeps the file descriptors it actually needs.

---

## Error Handling

Basic error handling is implemented to manage:
- Invalid files
- Command execution failures
- Pipe or fork errors

This ensures predictable behavior and avoids undefined states.

---

## Limitations

- Only two commands are supported
- No bonus features are implemented
- No here-doc support

The project intentionally stays within the mandatory scope.

---

## Why This Project Matters

Although `pipex` is a relatively small project, it played a key role in my understanding of:

- Command execution flow
- Child and parent process responsibilities
- File descriptor redirection
- How shell pipelines actually work under the hood

This knowledge was directly reused in more advanced projects such as `minishell`.

---

## Usage

```bash
make
./pipex infile "cmd1" "cmd2" outfile
```

---

## Author

**Anthony Goldberg** ***agoldber***

42 student – core curriculum completed