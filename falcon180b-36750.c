//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress input string using run-length encoding
char* compress(char* input) {
    int len = strlen(input);
    char* compressed = malloc(len + 1);
    int j = 0;
    for (int i = 0; i < len; i++) {
        if (i == 0 || input[i]!= input[i-1]) {
            compressed[j++] = input[i];
        }
        int count = 1;
        while (i < len - 1 && input[i] == input[i+1]) {
            count++;
            i++;
        }
        sprintf(&compressed[j], "%d", count);
        j += strlen(&compressed[j]);
    }
    compressed[j] = '\0';
    return compressed;
}

// Function to decompress compressed string
char* decompress(char* input) {
    int len = strlen(input);
    char* decompressed = malloc(len + 1);
    int j = 0;
    for (int i = 0; i < len; i++) {
        if (input[i]!= '0') {
            decompressed[j++] = input[i];
        } else {
            int count = 0;
            while (i < len - 1 && input[i] == '0') {
                count++;
                i++;
            }
            i--;
            while (count-- > 0) {
                decompressed[j++] = input[i];
            }
        }
    }
    decompressed[j] = '\0';
    return decompressed;
}

int main() {
    char* input = "aaabbbbbcc";
    char* compressed = compress(input);
    printf("Compressed string: %s\n", compressed);

    char* decompressed = decompress(compressed);
    printf("Decompressed string: %s\n", decompressed);

    free(compressed);
    free(decompressed);
    return 0;
}