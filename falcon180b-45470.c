//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress the input string using run-length encoding
char* compress(char* input) {
    int i, j, count = 1;
    char* output = malloc(strlen(input) + 1);

    strcpy(output, input);

    for (i = 0; i < strlen(output) - 1; i++) {
        if (output[i] == output[i + 1]) {
            count++;
        } else {
            sprintf(&output[i], "%d%c", count, output[i]);
            count = 1;
        }
    }

    sprintf(&output[strlen(output) - 1], "%d%c", count, output[strlen(output) - 1]);

    return output;
}

// Function to decompress the compressed string back to its original form
char* decompress(char* input) {
    int i, j, count = 0;
    char* output = malloc(strlen(input) + 1);

    for (i = 0; input[i]!= '\0'; i++) {
        if (isdigit(input[i])) {
            count = input[i] - '0';
            i++;
        } else {
            strncat(output, &input[i], 1);
        }

        for (j = 0; j < count; j++) {
            strncat(output, &input[i], 1);
        }
    }

    return output;
}

int main() {
    char* input = "aaabbbbbcc";
    char* compressed = compress(input);
    char* decompressed = decompress(compressed);

    printf("Input: %s\n", input);
    printf("Compressed: %s\n", compressed);
    printf("Decompressed: %s\n", decompressed);

    return 0;
}