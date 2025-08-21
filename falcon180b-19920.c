//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LEN 4096
#define MAX_CODE_SIZE 4096

typedef struct {
    char *code;
    int length;
} Code;

typedef struct {
    char *input;
    int input_len;
    char *output;
    int output_len;
    int code_len;
} Context;

char *compress(char *input, int input_len) {
    int i, j, k = 0;
    char *output = malloc(input_len + 1);
    memset(output, 0, input_len + 1);

    for (i = 0; i < input_len; i++) {
        for (j = 0; j < k; j++) {
            if (input[i] == output[j]) {
                output[j] = '1';
                output[j + 1] = '0';
                k++;
                break;
            }
        }
        if (j == k) {
            output[k++] = '0';
            output[k++] = input[i];
        }
    }

    return output;
}

void decompress(char *input, int input_len, char *output) {
    int i, j, k = 0;

    for (i = 0; i < input_len; i += 2) {
        if (input[i] == '1') {
            for (j = 0; j < k; j++) {
                if (output[j] == '0') {
                    output[j] = input[i + 1];
                    k++;
                }
            }
        } else {
            output[k++] = input[i + 1];
        }
    }

    output[k] = '\0';
}

int main() {
    char *input = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. ";
    int input_len = strlen(input);
    char *compressed = compress(input, input_len);
    int compressed_len = strlen(compressed);

    printf("Compressed: %s\n", compressed);

    char *decompressed = malloc(input_len + 1);
    decompress(compressed, compressed_len, decompressed);

    printf("Decompressed: %s\n", decompressed);

    free(compressed);
    free(decompressed);

    return 0;
}