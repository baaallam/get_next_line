*This project has been created as part of the 42 curriculum by kbaaalla.*

# get_next_line

## Description

`get_next_line` is a C function that returns **one line at a time** from a file
descriptor, each time it is called.

```c
char *get_next_line(int fd);
```

- It returns the line that was read, **including the trailing `\n`**, except for
  the last line of a file that does not end with a `\n`.
- It returns `NULL` when there is nothing left to read, or when an error occurs.
- It works on regular files, on standard input, and on pipes.
- The size of the `read()` buffer is defined at compile time with
  `-D BUFFER_SIZE=n` (default value: `1`).
- Only `read`, `malloc` and `free` are used. No `libft`, no `lseek`, no global
  variables.

The project teaches **static variables** (state preserved between calls),
dynamic memory management, and careful handling of edge cases (empty files,
missing trailing newline, very small / very large buffers, invalid file
descriptors).

### Bonus

The bonus version (`*_bonus.c / *_bonus.h`):

- uses **a single static variable**;
- handles **several file descriptors at the same time**: you can alternate calls
  between fd 3, 4, 5, ... without losing the reading state of any of them.

### Files

| File | Content |
|------|---------|
| `get_next_line.c` | `get_next_line`, `read_to_list`, `new_node`, `has_newline`, `line_len` |
| `get_next_line_utils.c` | `free_list`, `make_line`, `ft_lstlast`, `ft_strdup`, `clean_list` |
| `get_next_line.h` | prototypes, `t_list`, `BUFFER_SIZE` default |
| `get_next_line_bonus.c` | same as mandatory, with `static t_list *str[MAX_FD]` |
| `get_next_line_utils_bonus.c` | same helpers as mandatory |
| `get_next_line_bonus.h` | same as mandatory + `MAX_FD` (default `1024`) |

## Instructions

### Compilation

The files must be compiled together with your own `main`:

```bash
# mandatory
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c

# bonus
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line_bonus.c get_next_line_utils_bonus.c
```

The project also compiles **without** `-D BUFFER_SIZE` (the default value is `1`).

### Usage example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

The caller owns every returned line and must `free()` it.

### Testing

Recommended checks: `BUFFER_SIZE` = `1`, `2`, `42`, `9999`, `10000000`; empty file;
file without final `\n`; file containing only `\n`; consecutive empty lines;
a very long line (hundreds of thousands of characters); `stdin`; invalid or closed
file descriptors (`-1`, closed fd, `MAX_FD`, `5000`); and memory checks with
`valgrind --leak-check=full` (Linux), `leaks --atExit -- ./a.out` (macOS) or
`-fsanitize=address`.

## Algorithm

### Overview

Each file descriptor owns a **static linked list of buffers** (`t_list`).
Every node holds one chunk of text returned by a single `read()` call
(`BUFFER_SIZE` bytes at most, null-terminated).

```c
typedef struct s_list
{
	char			*content;
	struct s_list	*next;
}					t_list;
```

A call to `get_next_line(fd)` performs four steps:

1. **`read_to_list`**: while the last node does not contain a `\n`, allocate a
   new node, `read()` `BUFFER_SIZE` bytes into it and append it to the list.
   Stop on a `\n`, on end of file (`read` returns `0`) or on error (`-1`).
2. **`make_line`**: compute the length of the line with `line_len` (up to and
   including the first `\n`), allocate exactly that size and copy the characters
   across the nodes.
3. **`clean_list`**: keep only what is located **after** the `\n`. The old list
   is freed and replaced by a single node holding the remainder (or by `NULL`
   if nothing remains).
4. Return the line.

Because the remainder is stored in a `static` variable, the next call resumes
exactly where the previous one stopped.

### Why a linked list of buffers?

- **Never reads more than needed.** The function stops reading as soon as a
  newline is found, as required by the subject (the file is not read entirely
  before processing).
- **No repeated reallocation / copy.** With a plain string, concatenating a new
  chunk (`ft_strjoin`) copies the whole accumulated string every time, which
  costs `O(n^2)` for a long line read with a small `BUFFER_SIZE`. With a list,
  a chunk is appended in `O(1)` and the text is copied **once**, in
  `make_line`.
- **Works for any `BUFFER_SIZE`**: `1` produces many small nodes, `10000000`
  produces a single big node. The logic is identical.


### Memory management

- Every error path (`malloc` or `read` failure) frees the full list of the
  current file descriptor and returns `NULL`.
- At end of file the list is freed and the static pointer is reset to `NULL`.
- A node is never created empty: if `read` returns `0` or `-1`, the freshly
  allocated node and its buffer are freed immediately.

### Bonus: several file descriptors

The static variable becomes an array of list heads indexed by the file
descriptor:

```c
static t_list	*str[MAX_FD];   /* MAX_FD = 1024 by default */
```

Every operation uses `str[fd]` / `&str[fd]`, so each descriptor keeps its own
remainder and reading from one never disturbs another. File descriptors that
are negative or `>= MAX_FD` are rejected (`NULL`).

An array was chosen over a linked list of descriptors because it needs a single
static variable, is `O(1)` to access and keeps the code short and Norm-compliant.
The trade-off is the fixed upper bound `MAX_FD`, which can be overridden at
compile time (`-D MAX_FD=4096`).

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`, `man 2 open`
- *The C Programming Language*, Kernighan & Ritchie (static storage duration,
  pointers, memory)
- *The Linux Programming Interface*, Book by Michael Kerrisk (A Linux and UNIX®
 System Programming Handbook)
- Documentation of `valgrind`, `leaks` and AddressSanitizer
- Peer discussions and testers shared by other students for edge-case ideas

### Use of AI

AI  was used as a **learning assistant**, for:

- explaining the concept of static variables and the design of a linked list of
  buffers;
- suggesting test cases (buffer sizes, files without final newline, invalid file
  descriptors, performance on very long lines, memory-allocation failures);
