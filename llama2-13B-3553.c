//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024
#define REPETITION_THRESHOLD 3

typedef struct {
    char *str;
    int len;
} compressed_string_t;

void compress_string(compressed_string_t *str) {
    int i, j, k;
    char c, prev_c;
    int repeat_count = 0;

    for (i = 0; i < str->len; i++) {
        c = str->str[i];
        prev_c = (i > 0) ? str->str[i - 1] : '\0';

        if (c == prev_c) {
            repeat_count++;
            if (repeat_count >= REPETITION_THRESHOLD) {
                for (j = 0; j < repeat_count; j++) {
                    str->str[i + j] = c;
                }
                i += repeat_count - 1;
                repeat_count = 0;
            }
        } else {
            repeat_count = 0;
        }
    }

    if (repeat_count > 0) {
        for (j = 0; j < repeat_count; j++) {
            str->str[i + j] = c;
        }
    }
}

int main() {
    compressed_string_t str;
    str.str = (char *)malloc(MAX_LEN * sizeof(char));
    str.len = 0;

    // Compress a string
    compress_string(&str);

    // Print the compressed string
    printf("Compressed string: %s\n", str.str);

    free(str.str);
    return 0;
}