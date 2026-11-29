
# buffer.h

A small, lightweight, single-header C library for managing dynamically allocated byte buffers.

`buffer.h` provides a simple API for creating, resizing, reserving, appending, reading, and writing byte buffers. It is designed to be portable, dependency-light, and easy to integrate into C projects.

## Features

- Single-header implementation.
- Simple and minimal API.
- Dynamic memory allocation.
- Automatic capacity growth.
- Zero-initialization of newly allocated buffer contents.
- Buffer-to-buffer appending, including self-appending.
- Binary file reading and writing.
- No external dependencies.

## Getting Started

### Installation

Copy `buffer.h` into your project and include it wherever needed:

```c
#include "buffer.h"
```

In **exactly one** C source file, define `BUFFER_IMPLEMENTATION` before including the header:

```c
#define BUFFER_IMPLEMENTATION
#include "buffer.h"
```

This enables the function implementations.

### Basic Usage

```c
#include <stdio.h>

#include "buffer.h"

int main(void)
{
    buffer_t buffer = { 0 };

    if (buffer_create(&buffer, 16) == false)
    {
        fprintf(stderr, "Failed to create buffer.\n");
        return 1;
    }

    // Write some data.
    const char message[] = "Hello, buffer!";

    if (buffer_resize(&buffer, sizeof(message)) == false)
    {
        buffer_destroy(&buffer);
        return 1;
    }

    memcpy(buffer.data, message, sizeof(message));

    // Write buffer contents to a file.
    if (buffer_write_to_file(&buffer, "output.bin") == false)
    {
        fprintf(stderr, "Failed to write file.\n");
        buffer_destroy(&buffer);
        return 1;
    }

    buffer_destroy(&buffer);
    return 0;
}
```

The example uses `memcpy`, so include `<string.h>` when compiling it.

## API Reference

### Data Structure

```c
typedef struct buffer_t {
    void* data;
    size_t size;
    size_t capacity;
} buffer_t;
```

| Member | Description |
|---|---|
| `data` | Pointer to the allocated memory. |
| `size` | Number of valid bytes currently stored. |
| `capacity` | Total allocated storage in bytes. |

A buffer owns its allocated memory. Initialize buffers to zero before using them:

```c
buffer_t buffer = { 0 };
```

### Memory Management

#### `buffer_create`

```c
bool buffer_create(buffer_t* buffer, size_t size);
```

Initializes a buffer with the requested size.

If the buffer already owns allocated memory, that memory is released when creation succeeds.

#### `buffer_destroy`

```c
bool buffer_destroy(buffer_t* buffer);
```

Releases the buffer's allocated memory and resets its members to zero.

#### `buffer_reserve`

```c
bool buffer_reserve(buffer_t* buffer, size_t capacity);
```

Ensures that the buffer has at least the requested capacity.

Does not change the buffer's logical size or contents.

#### `buffer_resize`

```c
bool buffer_resize(buffer_t* buffer, size_t size);
```

Changes the logical size of the buffer.

- Increasing the size initializes newly exposed bytes to zero.
- Decreasing the size does not release allocated memory.
- Capacity grows automatically when necessary.

### Buffer Operations

#### `buffer_append`

```c
bool buffer_append(buffer_t* dst, const buffer_t* src);
```

Appends the contents of the source buffer to the destination buffer.

Supports appending a buffer to itself.

#### `buffer_read_from_file`

```c
bool buffer_read_from_file(buffer_t* dst, const char* file_name);
```

Reads an entire binary file into the destination buffer, replacing its existing contents on success.

#### `buffer_append_from_file`

```c
bool buffer_append_from_file(buffer_t* dst, const char* file_name);
```

Reads an entire binary file and appends its contents to the destination buffer.

#### `buffer_write_to_file`

```c
bool buffer_write_to_file(const buffer_t* src, const char* file_name);
```

Writes the contents of the source buffer to a binary file.

An existing file is overwritten.

## Error Handling

All functions return `bool`:

- `true` indicates success.
- `false` indicates failure.

Operations that allocate or modify buffer contents are designed to leave the existing contents intact when they fail.

## Important Notes

- Buffers must be initialized before use, typically with `{ 0 }`.
- Do not copy an initialized `buffer_t` structure by value. This would create multiple structures owning the same allocation.
- Always call `buffer_destroy` when a buffer is no longer needed.
- `buffer_read_from_file` uses file seeking to determine file size, so it is intended for seekable files.
- The library works with raw bytes and does not interpret buffer contents as strings or any particular data type.

## License

See [LICENSE](LICENSE).
