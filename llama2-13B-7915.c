//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_LEN 1024
#define CHAR_COUNT 8

struct compression_struct {
    char *original_data;
    char *compressed_data;
    int len;
};

void compress(struct compression_struct *compression) {
    int i, j, k;
    char current_char, prev_char, next_char;

    for (i = 0; i < compression->len; i++) {
        current_char = compression->original_data[i];
        prev_char = compression->original_data[i - 1];
        next_char = compression->original_data[i + 1];

        if (current_char == prev_char && current_char == next_char) {
            // Repetition found!
            for (j = i; j < compression->len; j++) {
                if (compression->original_data[j] != current_char) break;
            }
            // Compress the repetition
            compression->compressed_data[k] = current_char;
            k++;
            i = j;
            continue;
        }

        compression->compressed_data[k] = current_char;
        k++;
    }

    compression->len = k;
}

int main() {
    struct compression_struct compression;
    char original_data[] = "The quick brown fox jumps over the lazy dog";

    compression.original_data = original_data;
    compression.len = strlen(original_data);

    compress(&compression);

    printf("Compressed data: %s\n", compression.compressed_data);

    return 0;
}