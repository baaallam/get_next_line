# get_next_line

A C function that returns the next line read from a file descriptor, one call at a time.

```
char *get_next_line(int fd);
```

- Returns the line including its `\n` (the last line may have none).
- Returns `NULL` when there is nothing left to read, or on error.
- Compiled with `-Wall -Wextra -Werror -D BUFFER_SIZE=n`. `BUFFER_SIZE` must have a default if it is not passed.
- No global variables, no libft, no `lseek`. Helpers go in `get_next_line_utils.c`.

## Architecture

A **static linked list** (`t_list *str`) keeps the data that was read but not yet returned. Each node holds one chunk (up to `BUFFER_SIZE` bytes, null-terminated).

Each call to `get_next_line` does:

1. Validate `fd` and `BUFFER_SIZE`.
2. `read_to_list`: read chunks and append them until the list contains a `\n` or EOF is reached.
3. `make_line`: build the line (up to and including the first `\n`) from the list.
4. `clean_list`: remove the returned line from the list and keep only what comes after the `\n`.

## What is done

| Function | Role | Status |
|---|---|---|
| `has_newline(list)` | Returns 1 if any node contains `\n`, else 0. | Correct. Remove the blank line before `{` (Norm). |
| `ft_lstadd_back(lst, new)` | Appends a node (handles empty list). | Correct. |
| `read_to_list(fd, str)` | Reads chunks until `\n` or EOF. Returns 0 on error, 1 otherwise (EOF is not an error). | Correct, 25 lines (Norm limit). |
| `line_len(list)` | Counts characters up to and including the first `\n`, across nodes. | Correct. |
| `get_next_line(fd)` | Main function, architecture in place. | Compiles only once the missing functions exist. |

## What is left to build

1. **`make_line(list)`**
   - Get the length with `line_len`.
   - Allocate `length + 1`. Return `NULL` if it fails.
   - Walk the nodes and copy characters, stopping after the `\n` or at the end of the list.
   - Terminate with `'\0'`.
   - Track three things: current node, position inside the node, position in the line.

2. **`clean_list(&str)`**
   - Free the nodes that were fully consumed.
   - If a node is partly consumed, keep only what comes after the `\n`.
   - If nothing remains, `*str` must become `NULL`.
   - Decide how it signals failure (a failed allocation) and make sure nothing leaks.

3. **`free_list(&str)`**
   - Free every node and its `content`, then set `*str` to `NULL`.

4. **`get_next_line.h`**
   - The `t_list` struct (`content`, `next`), all prototypes, the includes (`stdlib.h`, `unistd.h`), and a default `BUFFER_SIZE` with `#ifndef`.
   - Add include guards.

5. **Files and Norm**
   - Max 5 functions per file: move `has_newline`, `ft_lstadd_back`, `line_len`, `free_list` to `get_next_line_utils.c`.
   - Max 25 lines per function, 5 variables, tabs in declarations, no blank lines inside functions except after the declarations.
   - Run `norminette`.

## Known point to fix in `get_next_line`

If `clean_list` fails, the code frees `line` but not the static list. Decide what else must be freed there.

## Test plan

- Empty file.
- File with no trailing `\n`.
- File with only `\n` characters.
- One very long line.
- `BUFFER_SIZE` = 1, 42, 9999, 10000000.
- Invalid fd (`-1`, closed fd).
- Reading from stdin.
- Check leaks with `valgrind --leak-check=full`.

## Bonus (later)

Support several file descriptors at once, with one static variable (an array indexed by fd).