//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: complex
#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    unsigned char *buf;
    size_t size;
    size_t used;
} buffer;

buffer* buf_new(size_t init_size) {
    buffer *b = malloc(sizeof(buffer));
    if (!b) return NULL;
    b->buf = malloc(init_size);
    if (!b->buf) {
        free(b);
        return NULL;
    }
    b->size = init_size;
    b->used = 0;
    return b;
}

void buf_free(buffer *b) {
    if (!b) return;
    free(b->buf);
    free(b);
}

int buf_append(buffer *b, const void *data, size_t size) {
    if (!b) return -1;
    if (b->used + size > b->size) {
        size_t new_size = b->size * 2;
        if (new_size < b->used + size) new_size = b->used + size;
        unsigned char *new_buf = realloc(b->buf, new_size);
        if (!new_buf) return -1;
        b->buf = new_buf;
        b->size = new_size;
    }
    memcpy(b->buf + b->used, data, size);
    b->used += size;
    return 0;
}

char *buf_to_str(buffer *b) {
    if (!b) return NULL;
    char *str = malloc(b->used + 1);
    if (!str) return NULL;
    memcpy(str, b->buf, b->used);
    str[b->used] = '\0';
    return str;
}

size_t buf_get_compress_size(buffer *b) {
    if (!b) return 0;
    size_t size = 0;
    unsigned char prev = 0;
    int cnt = 0;
    for (size_t i = 0; i < b->used; i++) {
        unsigned char curr = b->buf[i];
        if (curr == prev) {
            cnt++;
        } else {
            if (cnt > 1) size += 2;
            else size++;
            prev = curr;
            cnt = 1;
        }
    }
    if (cnt > 1) size += 2;
    else size++;
    return size;
}

unsigned char *buf_compress(buffer *b) {
    if (!b) return NULL;
    size_t compress_size = buf_get_compress_size(b);
    unsigned char *out = malloc(compress_size);
    if (!out) return NULL;
    unsigned char prev = 0;
    int cnt = 0;
    size_t out_idx = 0;
    for (size_t i = 0; i < b->used; i++) {
        unsigned char curr = b->buf[i];
        if (curr == prev) {
            cnt++;
        } else {
            if (cnt > 1) {
                out[out_idx++] = prev;
                out[out_idx++] = cnt;
            } else {
                out[out_idx++] = prev;
            }
            prev = curr;
            cnt = 1;
        }
    }
    if (cnt > 1) {
        out[out_idx++] = prev;
        out[out_idx++] = cnt;
    } else {
        out[out_idx++] = prev;
    }
    return out;
}

size_t buf_get_decompress_size(buffer *b) {
    if (!b) return 0;
    size_t size = 0;
    for (size_t i = 0; i < b->used; i++) {
        unsigned char curr = b->buf[i];
        if (i + 1 < b->used && curr == b->buf[i + 1]) {
            size++;
            i++;
        } else {
            size++;
        }
    }
    return size;
}

unsigned char *buf_decompress(buffer *b) {
    if (!b) return NULL;
    size_t decompress_size = buf_get_decompress_size(b);
    unsigned char *out = malloc(decompress_size);
    if (!out) return NULL;
    size_t out_idx = 0;
    for (size_t i = 0; i < b->used; i++) {
        unsigned char curr = b->buf[i];
        if (i + 1 < b->used && curr == b->buf[i + 1]) {
            for (int j = 0; j < b->buf[i + 1]; j++) {
                out[out_idx++] = curr;
            }
            i++;
        } else {
            out[out_idx++] = curr;
        }
    }
    return out;
}

int main() {
    char *str = "AAABBBCCCCDDDDEEEEEEFFFFFFFGGGGGGGHHHHHIIIIJJJJJKKKKLLLLMMMMNNNNOOOOPPPPQQQQQRRRRRSSSSSTTTTUUUUUVVVVVWWWWXXXXXYYYYYZZZZ";
    buffer *b = buf_new(strlen(str));
    buf_append(b, str, strlen(str));
    
    unsigned char *compressed = buf_compress(b);
    size_t compressed_size = buf_get_compress_size(b);
    printf("Compressed size: %zu\n", compressed_size);
    
    unsigned char *decompressed = buf_decompress(b);
    size_t decompressed_size = buf_get_decompress_size(b);
    printf("Decompressed size: %zu\n", decompressed_size);
    
    char *decompressed_str = buf_to_str(b);
    printf("Decompressed string: %s\n", decompressed_str);
    
    free(compressed);
    free(decompressed);
    free(decompressed_str);
    buf_free(b);
    return 0;
}