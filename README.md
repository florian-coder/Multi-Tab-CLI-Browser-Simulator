# Multi-Tab CLI Browser Simulator

Console program written in C99 that simulates a browser with multiple tabs and independent Back/Forward history per tab. Tabs live in a circular doubly linked list with a sentinel node; navigation history is stored in two list-backed stacks that mirror real browser behavior.

## Table of contents
- Quick start
- Running the program
- Repository layout
- Input file (`tema1.in`)
- Full example (all commands)
- Command reference
- Output file (`tema1.out`)
- Data structures and memory model
- Time complexity
- Debugging
- Known limitations

## Quick start
- Requirements: `gcc`/`clang` and `make`.
- Build: `make build` (produces `./tema1`).
- Run: place `tema1.in` in the project root, then `./tema1`; results are written to `tema1.out`.
- Clean: `make clean`.
- Manual compile (equivalent flags): `gcc -Wall -Wextra -std=c99 -g -Iinclude src/main.c src/structs.c src/commands.c -o tema1`.

## Running the program
1) From the project root (folder with `Makefile`), create or update `tema1.in` with the desired input.  
2) Build: `make build` (or use the manual compile command above).  
3) Run: `./tema1` — it reads `tema1.in` and overwrites/creates `tema1.out` in the same directory.  
4) Inspect results: `cat tema1.out`.  
5) Iterate: edit `tema1.in` and rerun `./tema1`; output is refreshed each time.  
6) Cleanup: `make clean` removes the binary, `tema1.out`, `tema1.in`, and `rezultat_valgrind.txt`.

## Repository layout
- `include/structs.h` — data structure definitions for pages, tabs, stacks, and lists.
- `include/commands.h` — command declarations.
- `src/main.c` — file I/O and the command dispatch loop.
- `src/structs.c` — implementations for the circular doubly linked list, stack helpers, and browser creation/destruction.
- `src/commands.c` — command implementations (`NEW_TAB`, `CLOSE`, `OPEN`, `NEXT`, `PREV`, `PAGE`, `BACKWARD`, `FORWARD`, `PRINT`, `PRINT_HISTORY`).
- `enunt-t1.pdf` — assignment statement.
- `tema1.out` — output file created by the program (overwritten on each run).

## Input file (`tema1.in`)
1. Integer `P`: number of pages available to all tabs.
2. For each page (P blocks of 3 lines):
   - Line 1: `id` (int).
   - Line 2: `url` (up to 49 characters; the trailing newline from the file is kept).
   - Line 3: `description` (stored exactly as read, including its newline).
3. Integer `N`: number of commands.
4. `N` commands separated by whitespace (typically one per line).

Notes:
- The browser starts with a single tab (`id = 0`) that cannot be closed.
- Every new tab opens with a default page: `id = 0`, `url = https://acs.pub.ro/`, `description = Computer Science`.

Minimal example:
```text
2
1
https://example.com/
Example page
2
https://another.test/
Another page
5
PAGE 1
NEW_TAB
PAGE 2
BACKWARD
PRINT
```

## Full example (all commands)
The input below exercises every supported command, including tab navigation and history operations:
```text
3
1
https://example.com/
Example home
2
https://news.site/
News page
3
https://docs.site/
Docs page
14
PAGE 1
NEW_TAB
PAGE 2
NEW_TAB
NEXT
PREV
OPEN 1
BACKWARD
FORWARD
PRINT
PRINT_HISTORY 1
CLOSE
NEXT
PRINT
```

What happens:
- Start in tab `0`; open page `1`.
- Create tab `1`, open page `2`, then create tab `2`.
- Move between tabs with `NEXT`/`PREV`, then jump to tab `1` with `OPEN 1`.
- Use `BACKWARD` / `FORWARD` to walk history in tab `1`.
- `PRINT` shows tab order from the current tab; `PRINT_HISTORY 1` shows URLs for tab `1`.
- `CLOSE` removes tab `1` (tab `0` becomes current), `NEXT` moves to tab `2`, and the final `PRINT` reflects the remaining tabs.

Resulting `tema1.out` for that input:
```text
1 2 0
News page

https://news.site/
https://acs.pub.ro/
2 0
Computer Science
```
Note: descriptions from `tema1.in` keep their trailing newline; when printed with `PRINT`, this produces the blank line seen after `News page`.

## Command reference
All commands are case-sensitive and match the tokens below.
- `NEW_TAB` — create a new tab with the default page, append it to the tab list, and focus it.
- `CLOSE` — close the current tab; focus moves to the previous tab in the list (or the next one if needed). Closing tab `0` emits `403 Forbidden`.
- `OPEN <id>` — switch focus to the tab with the given id; emits `403 Forbidden` if it does not exist.
- `NEXT` — move focus to the next tab (circular traversal).
- `PREV` — move focus to the previous tab (circular traversal).
- `PAGE <id>` — open the page with the given id in the current tab. The current page is pushed to `BACKWARD`, the `FORWARD` stack is cleared, and `403 Forbidden` is printed if the page id is unknown.
- `BACKWARD` — move to the previous page: push the current page to `FORWARD` and pop from `BACKWARD`. Emits `403 Forbidden` if `BACKWARD` is empty.
- `FORWARD` — move forward in history: push the current page to `BACKWARD` and pop from `FORWARD`. Emits `403 Forbidden` if `FORWARD` is empty.
- `PRINT` — print tab ids starting from the current tab and wrapping once (space-separated), then print the current page description on the next line.
- `PRINT_HISTORY <id>` — for the requested tab, print URLs in this order: `FORWARD` stack from oldest to newest, current page, `BACKWARD` stack from newest to oldest. Emits `403 Forbidden` if the tab does not exist.

## Output file (`tema1.out`)
- Every command writes its result to `tema1.out` in the same order the commands are read.
- Errors are reported exactly as `403 Forbidden` followed by a newline.

## Data structures and memory model
- Tabs: circular doubly linked list with a sentinel node; each node stores a `tab` with an id, the current page pointer, and two stacks.
- History: `BACKWARD` and `FORWARD` are list-backed stacks (sentinel node + push/pop at the head).
- Pages: `struct page` holds `id`, `url[50]`, and a dynamically allocated `description`.
- Navigation rules:
  - `PAGE` clones the current page into `BACKWARD`, clears `FORWARD`, and loads the requested page as the new current page.
  - `BACKWARD`/`FORWARD` move pointers between the stacks and `currentPage` without copying page contents.
- Cleanup: closing a tab frees its current page and all pages in both stacks; `destroy_browser` frees all remaining tabs and lists.

## Time complexity
- `NEW_TAB`: O(1)
- `CLOSE`: O(T) to locate the current tab + O(1) removal
- `OPEN <id>`: O(T)
- `NEXT` / `PREV`: O(T) to find the current node, then O(1) move
- `PAGE <id>`: O(P) to find the page + O(F) to clear `FORWARD`
- `BACKWARD` / `FORWARD`: O(1)
- `PRINT`: O(T)
- `PRINT_HISTORY <id>`: O(F + B)

Symbols: `T` = number of tabs, `P` = pages defined in the input, `F` = size of the forward stack for the current tab, `B` = size of the backward stack for the current tab.

## Debugging
Build with debug symbols and run under Valgrind:
```bash
gcc -Wall -Wextra -std=c99 -g -Iinclude src/main.c src/structs.c src/commands.c -o tema1
valgrind --leak-check=full --show-leak-kinds=all ./tema1
```

## Known limitations
- Input and output file names are fixed (`tema1.in` and `tema1.out`); there is no CLI configuration or interactive mode.
- Input is assumed to be well-formed; malformed input may lead to undefined behavior.
- URLs are limited to 49 characters plus the null terminator (array of size 50).
- Descriptions are stored exactly as read (including trailing newlines).
- Single-threaded; no persistence between runs.
