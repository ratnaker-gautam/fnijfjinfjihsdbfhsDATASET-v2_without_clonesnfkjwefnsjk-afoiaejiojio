//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    size_t size;
    size_t capacity;
} buffer_t;

buffer_t *buffer_new() {
    buffer_t *buf = malloc(sizeof(buffer_t));
    if (buf == NULL) {
        return NULL;
    }
    buf->data = malloc(1024);
    if (buf->data == NULL) {
        free(buf);
        return NULL;
    }
    buf->size = 0;
    buf->capacity = 1024;
    return buf;
}

void buffer_free(buffer_t *buf) {
    free(buf->data);
    free(buf);
}

int buffer_append(buffer_t *buf, const void *data, size_t size) {
    if (buf->size + size > buf->capacity) {
        size_t new_capacity = buf->capacity * 2;
        while (new_capacity < buf->size + size) {
            new_capacity *= 2;
        }
        unsigned char *new_data = realloc(buf->data, new_capacity);
        if (new_data == NULL) {
            return -1;
        }
        buf->data = new_data;
        buf->capacity = new_capacity;
    }
    memcpy(buf->data + buf->size, data, size);
    buf->size += size;
    return 0;
}

int buffer_compress(
    buffer_t *buf,
    const unsigned char *src,
    size_t src_size) {
    unsigned char *out = buf->data;
    unsigned char *end = out + buf->size;
    unsigned char *last = src + src_size;
    unsigned char *cur = src;
    while (cur < last) {
        unsigned char b = *cur++;
        size_t count = 1;
        while (cur < last && *cur == b) {
            count++;
            cur++;
        }
        if (count == 1) {
            *out++ = b;
        } else {
            *out++ = b | 0x80;
            *out++ = count - 1;
        }
    }
    buf->size = end - buf->data;
    return 0;
}

int buffer_decompress(
    buffer_t *buf,
    const unsigned char *src,
    size_t src_size) {
    unsigned char *out = buf->data;
    unsigned char *end = out + buf->size;
    unsigned char *last = src + src_size;
    unsigned char *cur = src;
    while (cur < last) {
        unsigned char b = *cur++;
        if (b & 0x80) {
            size_t count = *cur++ + 1;
            while (count--) {
                *out++ = b & 0x7f;
            }
        } else {
            *out++ = b;
        }
    }
    buf->size = end - buf->data;
    return 0;
}

int main() {
    buffer_t *buf = buffer_new();
    if (buf == NULL) {
        return EXIT_FAILURE;
    }
    const char *input = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
    size_t input_size = strlen(input);
    buffer_append(buf, input, input_size);
    printf("Input: %s\n", input);
    buffer_compress(buf, (unsigned char *)input, input_size);
    printf("Compressed: ");
    for (size_t i = 0; i < buf->size; i++) {
        printf("%02x", buf->data[i]);
    }
    printf("\n");
    buffer_decompress(buf, buf->data, buf->size);
    printf("Decompressed: %s\n", buf->data);
    buffer_free(buf);
    return EXIT_SUCCESS;
}