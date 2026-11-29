#ifndef BUFFER_H
#define BUFFER_H

// -----------------------------------------------------------------------------
//
// buffer.h - 1.0.0
// Copyright (C) 2026
//
// A small, lightweight, single-header C library for managing dynamically
// allocated byte buffers.
//
// -----------------------------------------------------------------------------
//
// MIT License
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
// -----------------------------------------------------------------------------
//
// Define BUFFER_IMPLEMENTATION in exactly one C translation unit.
// Please refer to README.md for more details.
//
// -----------------------------------------------------------------------------

#include <stddef.h>
#include <stdbool.h>

typedef struct buffer_t {
    void* data;
    size_t size;
    size_t capacity;
} buffer_t;

bool buffer_create(buffer_t* buffer, size_t size);
bool buffer_destroy(buffer_t* buffer);

bool buffer_reserve(buffer_t* buffer, size_t capacity);
bool buffer_resize(buffer_t* buffer, size_t size);

bool buffer_append(buffer_t* dst, const buffer_t* src);

bool buffer_read_from_file(buffer_t* dst, const char* file_name);
bool buffer_append_from_file(buffer_t* dst, const char* file_name);
bool buffer_write_to_file(const buffer_t* src, const char* file_name);

#ifdef BUFFER_IMPLEMENTATION

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#define BUFFER_INITIAL_CAPACITY 0x10000

bool buffer_create(buffer_t* buffer, size_t size)
{
    if (buffer == NULL) return false;

    buffer_t temp = { 0 };
    if (buffer_resize(&temp, size) == false) return false;

    free(buffer->data);
    *buffer = temp;
    return true;
}

bool buffer_destroy(buffer_t* buffer)
{
    if (buffer == NULL) return false;

    free(buffer->data);
    *buffer = (buffer_t){ 0 };
    return true;
}

bool buffer_reserve(buffer_t* buffer, size_t capacity)
{
    if (buffer == NULL) return false;
    if (capacity <= buffer->capacity) return true;

    size_t new_capacity = buffer->capacity;
    if (new_capacity == 0) new_capacity = BUFFER_INITIAL_CAPACITY;
    while (new_capacity < capacity)
    {
        if (new_capacity > SIZE_MAX / 2)
        {
            new_capacity = capacity;
            break;
        }
        new_capacity *= 2;
    }

    void* data = realloc(buffer->data, new_capacity);
    if (data == NULL) return false;

    buffer->data = data;
    buffer->capacity = new_capacity;
    return true;
}

bool buffer_resize(buffer_t* buffer, size_t size)
{
    if (buffer == NULL) return false;
    if (size == buffer->size) return true;

    if (size > buffer->capacity)
    {
        if (buffer_reserve(buffer, size) == false) return false;
    }

    if (size > buffer->size)
    {
        memset((unsigned char*)buffer->data + buffer->size, 0,
               size - buffer->size);
    }

    buffer->size = size;
    return true;
}

bool buffer_append(buffer_t* dst, const buffer_t* src)
{
    if ((dst == NULL) || (src == NULL)) return false;
    if (src->size == 0) return true;
    if ((src->data == NULL) || ((dst->size > 0) && (dst->data == NULL)))
        return false;

    if (src->size > SIZE_MAX - dst->size) return false;

    size_t old_size = dst->size;
    size_t new_size = old_size + src->size;

    if (buffer_reserve(dst, new_size) == false) return false;

    if (dst == src)
    {
        memmove((unsigned char*)dst->data + old_size, dst->data, old_size);
    }
    else
    {
        memcpy((unsigned char*)dst->data + old_size, src->data, src->size);
    }
    dst->size = new_size;
    return true;
}

bool buffer_read_from_file(buffer_t* dst, const char* file_name)
{
    if ((dst == NULL) || (file_name == NULL)) return false;

    FILE* file = fopen(file_name, "rb");
    if (file == NULL) return false;

    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return false;
    }

    long file_size = ftell(file);
    if ((file_size < 0) || ((uintmax_t)file_size > SIZE_MAX))
    {
        fclose(file);
        return false;
    }

    if (fseek(file, 0, SEEK_SET) != 0)
    {
        fclose(file);
        return false;
    }

    buffer_t temp = { 0 };
    bool result = true;
    size_t size = (size_t)file_size;
    if (size > 0)
    {
        if (buffer_reserve(&temp, size) == false)
        {
            result = false;
        }
        else
        {
            size_t read = fread(temp.data, 1, size, file);
            if (read != size) result = false;
        }
    }

    if (fclose(file) != 0) result = false;

    if (result == false)
    {
        buffer_destroy(&temp);
        return false;
    }

    temp.size = size;
    free(dst->data);
    *dst = temp;
    return true;
}

bool buffer_append_from_file(buffer_t* dst, const char* file_name)
{
    buffer_t append = { 0 };
    if (buffer_read_from_file(&append, file_name) == false) return false;

    bool result = buffer_append(dst, &append);
    buffer_destroy(&append);

    return result;
}

bool buffer_write_to_file(const buffer_t* src, const char* file_name)
{
    if ((src == NULL) || (file_name == NULL)) return false;
    if ((src->size > 0) && (src->data == NULL)) return false;

    FILE* file = fopen(file_name, "wb");
    if (file == NULL) return false;

    size_t written = 0;
    if (src->size > 0) written = fwrite(src->data, 1, src->size, file);

    bool success = (written == src->size);
    if (fclose(file) != 0) success = false;

    return success;
}

#endif // BUFFER_IMPLEMENTATION

#endif // BUFFER_H
