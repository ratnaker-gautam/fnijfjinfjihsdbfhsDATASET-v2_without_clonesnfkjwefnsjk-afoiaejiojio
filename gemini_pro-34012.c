//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom compression algorithm: Super Saiyan Compression
#define SUPER_SAIYAN_LEVEL 9000

void compress(char *input, char **output) {
    int input_len = strlen(input);
    *output = malloc((input_len + 1) * sizeof(char));

    int output_len = 0;
    char prev_char = '\0';
    int consecutive_count = 0;

    for (int i = 0; i < input_len; i++) {
        char curr_char = input[i];

        if (curr_char == prev_char) {
            consecutive_count++;
        } else {
            if (consecutive_count > 0) {
                (*output)[output_len++] = prev_char;
                (*output)[output_len++] = consecutive_count + '0';
            }
            prev_char = curr_char;
            consecutive_count = 1;
        }
    }

    if (consecutive_count > 0) {
        (*output)[output_len++] = prev_char;
        (*output)[output_len++] = consecutive_count + '0';
    }
    (*output)[output_len] = '\0';
}

void decompress(char *input, char **output) {
    int input_len = strlen(input);
    *output = malloc((input_len * SUPER_SAIYAN_LEVEL + 1) * sizeof(char));

    int output_len = 0;

    for (int i = 0; i < input_len; i++) {
        char curr_char = input[i];
        i++;
        char count_char = input[i];
        int count = count_char - '0';

        for (int j = 0; j < count; j++) {
            (*output)[output_len++] = curr_char;
        }
    }
    (*output)[output_len] = '\0';
}

int main() {
    char input[] = "AAAAAAAAAABBBCCCCDDDDDEEEEEEEEEEEEEEEE";
    printf("Original Input: %s\n", input);

    char *compressed;
    compress(input, &compressed);
    printf("Compressed Output: %s\n", compressed);

    char *decompressed;
    decompress(compressed, &decompressed);
    printf("Decompressed Output: %s\n", decompressed);

    free(compressed);
    free(decompressed);

    return 0;
}