//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress a string using run-length encoding
char* compress(char* input) {
    int i = 0, j = 0;
    char* output = (char*)malloc(strlen(input) + 1);
    output[0] = '\0';

    while (input[i]) {
        if (i > 0 && input[i] == input[i - 1]) {
            int count = 1;
            while (i < strlen(input) - 1 && input[i] == input[i + 1]) {
                count++;
                i++;
            }
            sprintf(&output[j], "%d%c", count, input[i]);
            j += 2 + count;
            i += count;
        } else {
            output[j++] = input[i++];
        }
    }

    return output;
}

// Function to decompress a compressed string
char* decompress(char* input) {
    int i = 0, j = 0;
    char* output = (char*)malloc((strlen(input) / 2) + 1);
    output[0] = '\0';

    while (input[i]) {
        if (input[i] >= '0' && input[i] <= '9') {
            int count = input[i] - '0';
            while (i < strlen(input) && input[i] >= '0' && input[i] <= '9') {
                count = count * 10 + (input[i] - '0');
                i++;
            }
            strncat(output, &input[i], count);
            i += count;
        } else {
            output[j++] = input[i++];
        }
    }

    return output;
}

int main() {
    char* input = "aaabbbbbcc";
    char* compressed = compress(input);
    printf("Compressed: %s\n", compressed);

    char* decompressed = decompress(compressed);
    printf("Decompressed: %s\n", decompressed);

    free(compressed);
    free(decompressed);

    return 0;
}