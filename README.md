*This project has been created as part of the 42 curriculum by ayteyssi.*

# get_next_line

## 📝 Description
`get_next_line` is a function that reads a file descriptor **line by line**, returning a freshly allocated string for each call.  
Its purpose is to create a lightweight line-reading utility similar to higher-level functions, but implemented strictly with low-level system calls.

The function prototype is:

```C
char *get_next_line(int fd);
```

---

## 🚀 Features
### ✔ Mandatory Behavior
| Feature              | Description                                                         |
| -------------------- | ------------------------------------------------------------------- |
| Line-by-line reading | Returns one line per call                                   |
| Newline handling     | The returned line **includes** `\n` if found                        |
| Static buffer        | Stores leftover unread data between calls                           |
| Works on stdin       | Can be used interactively (e.g. terminal input)          |
| Configurable buffer  | `BUFFER_SIZE` can be set during compilation with `-D BUFFER_SIZE=n` |


### ⭐ Bonus Features
| Feature                | Description                                            |
| ---------------------- | ------------------------------------------------------ |
| Multiple FDs           | Handles multiple file descriptors simultaneously without losing state |
| Single static variable | Required by the subject’s bonus rules                  |

---

## 🧩 Algorithm & Implementation Details

### Buffering Logic
`get_next_line` uses a static buffer to store previously read data that was not yet returned.
This allows the function to:

- Avoid re-reading already retrieved content

- Minimize system calls

- Properly extract lines even if they span multiple read() calls

Whenever a newline is found:

- The current line is assembled

- The buffer is “shifted” to remove the consumed characters

### Main Internal Components
- ```gnl_join()```
Dynamically concatenates the existing line with newly read data.

- ```search_line_feed()```
Searches for the index of `\n` inside the buffer.

- ```next_line()```
Performs repeated `read()` calls until a full line is found or end of file is reached.

- ```memmove_buff()```
Removes consumed characters from the buffer after extracting a line.

### Bonus Implementation
The bonus replaces the single static buffer,
```C
static char buff[BUFFER_SIZE + 1];
```

 with :

```C
static char buff[1024][BUFFER_SIZE + 1];
```
Each file descriptor is assigned its own internal buffer, enabling calls such as:

```C
get_next_line(fd1);
get_next_line(fd2);
get_next_line(fd1);
```
without losing track of reading progress.

### Design Choices

- **Non-allocated buffer** which simplifies the process if an error occurs. And which doesn't create leaks if if the file isn't read entirely.

- **Safe dynamic allocation** with immediate cleanup on failure.

---

## 🛠 Instructions

### 📦 Compilation
You must compile with the following flags:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 <files>.c
```
If `-D BUFFER_SIZE=n` is not provided, the **default BUFFER_SIZE** (100) defined inside
get_next_line.h is used.

Make sure to compile **only the mandatory part**, or **only the bonus part** (*_bonus.c/h files).

Example :
```C
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int		fd = open("file.txt", O_RDONLY);
    char	*line;

	line = get_next_line(fd);
	printf("%s", line);
    while (line != NULL)
    {
		line = get_next_line(fd);
        printf("%s", line);
        free(line);
    }
    close(fd);
}
```
✔ Behavior on STDIN
```bash
$>./a.out
hello
```
**--> returns "hello\n"**

---

## 📚 Resources
### Documentation & References
- ```man read```

- Articles about static variables in C (https://www.geeksforgeeks.org/c/static-variables-in-c/)

- 42 subject PDF for get_next_line

### Use of AI in This Project
#### AI assistance was only used for:

- Help writing and structuring this README.md

#### AI was not used for:

- Writing or debugging code

- Designing the algorithm

- Implementing mandatory or bonus logic

- All logic and implementation details were developed manually.