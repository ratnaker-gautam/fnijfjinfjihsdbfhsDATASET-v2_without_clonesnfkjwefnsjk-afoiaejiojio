//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned char *data;
    size_t size;
} buffer;

static buffer *buffer_new(size_t size) {
    buffer *buf = malloc(sizeof(buffer));
    if (!buf) return NULL;

    buf->data = malloc(size);
    if (!buf->data) {
        free(buf);
        return NULL;
    }

    buf->size = size;
    return buf;
}

static void buffer_free(buffer *buf) {
    if (!buf) return;

    free(buf->data);
    free(buf);
}

static int buffer_compress(buffer *buf, unsigned char *out, size_t *out_size) {
    size_t i, j;
    unsigned char *p;

    p = out;
    for (i = 0; i < buf->size; i++) {
        *p++ = buf->data[i];
    }

    j = i;
    while (i > 0) {
        if (buf->data[i - 1] == buf->data[i]) {
            i--;
            continue;
        }

        *p++ = j - i;
        *p++ = buf->data[i];
        i--;

        while (i > 0) {
            if (buf->data[i - 1] == buf->data[i]) {
                i--;
                continue;
            }

            *p++ = buf->data[i];
            i--;
        }
    }

    *out_size = p - out;
    return 0;
}

static int buffer_decompress(unsigned char *in, size_t in_size, buffer *buf) {
    size_t i, j;
    unsigned char *p;

    p = in;
    for (i = 0; i < in_size; i++) {
        if (*p <= 127) {
            buf->data[i] = *p++;
        } else {
            j = *p++ + i + 1;
            while (i < j) {
                buf->data[i++] = *p++;
            }
        }
    }

    buf->size = i;
    return 0;
}

int main(void) {
    buffer *buf = buffer_new(1024);
    if (!buf) return EXIT_FAILURE;

    // Initialize the buffer with some data
    for (size_t i = 0; i < buf->size; i++) {
        buf->data[i] = rand() % 256;
    }

    // Compress the buffer
    size_t compressed_size = 0;
    unsigned char *compressed_data = malloc(buf->size);
    if (!compressed_data) {
        buffer_free(buf);
        return EXIT_FAILURE;
    }

    int err = buffer_compress(buf, compressed_data, &compressed_size);
    if (err) {
        free(compressed_data);
        buffer_free(buf);
        return EXIT_FAILURE;
    }

    // Decompress the buffer
    buffer *decompressed_buf = buffer_new(buf->size);
    if (!decompressed_buf) {
        free(compressed_data);
        buffer_free(buf);
        return EXIT_FAILURE;
    }

    err = buffer_decompress(compressed_data, compressed_size, decompressed_buf);
    if (err) {
        free(compressed_data);
        free(decompressed_buf);
        buffer_free(buf);
        return EXIT_FAILURE;
    }

    // Verify that the decompressed buffer is identical to the original buffer
    if (memcmp(buf->data, decompressed_buf->data, buf->size) != 0) {
        fprintf(stderr, "Error: decompressed buffer is not identical to original buffer\n");
        free(compressed_data);
        free(decompressed_buf);
        buffer_free(buf);
        return EXIT_FAILURE;
    }

    // Clean up
    free(compressed_data);
    free(decompressed_buf);
    buffer_free(buf);

    return EXIT_SUCCESS;
}