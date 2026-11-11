*This project has been created as part of the 42 curriculum by <your_login>.*

# get_next_line

## Description

**get_next_line** is a C function that reads a text file descriptor **one line at a time**.

```c
char *get_next_line(int fd);
```

- Each call returns the next line, including the terminating `\n` (except for the last line if the file does not end with one).
- It returns `NULL` when there is nothing left to read, or when an error occurs.
- It works with files and standard input, with any `BUFFER_SIZE`.
- Allowed external functions: `read`, `malloc`, `free`.

The goal of the project is to learn about **static variables**, **file descriptors**, and **dynamic memory management** in C.

### Files

| File | Role |
|------|------|
| `get_next_line.c` | Main function |
| `get_next_line_utils.c` | Helper functions |
| `get_next_line.h` | Prototypes and `BUFFER_SIZE` default |

## Instructions

### Compilation

With a chosen buffer size:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

Without the flag (uses the default value defined in the header):

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c
```

`main.c` is your own test file (not submitted).

### Usage

Call `get_next_line()` in a loop until it returns `NULL`, and `free()` each returned line.

### Testing ideas

- `BUFFER_SIZE` = 1, 42, 9999, 10000000
- Empty file, file without a final `\n`, file with only `\n`, very long lines
- Standard input (`./a.out < file` or typing in the terminal)
- Invalid fd (`-1`) and closed fd
- Memory leaks (`valgrind --leak-check=full`)

## Algorithm

> **To complete yourself — this section must describe and justify YOUR approach.**
> Answer these questions in your own words:
>
> 1. **What is stored in the static variable, and why is it needed?**
> 2. **How do you read?** When do you call `read()`, and when do you stop?
> 3. **How do you extract the line** from what has been read, and **what do you keep** for the next call?
> 4. **How is memory managed?** Who allocates, who frees, and when?
> 5. **Which edge cases** do you handle (end of file, read error, empty file, `BUFFER_SIZE` = 1 or very large)?
> 6. **Why this approach?** What are its advantages, and what is its time/space complexity?

## Resources

### References

- `man 2 read`, `man 3 malloc`, `man 3 free`
- Articles and tutorials on C static variables and file descriptors
- *(add the exact links you used)*

### Use of AI
