//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

// Custom Compression Algorithm
int custom_compression(char* str, int* compressed_length) {
    int compressed_len = 0;
    int i = 0;
    int j = 0;

    for (i = 0; i < strlen(str); i++) {
        int char_count = 1;
        while (i + 1 < strlen(str) && str[i] == str[i + 1]) {
            char_count++;
            i++;
        }

        if (char_count > 1) {
            compressed_len += 1;
            compressed_len += char_count;
            str[j++] = str[i];
            str[j++] = char_count;
            i = i + 1;
        }
    }

    // Add a delimiter to the end of the compressed string
    compressed_len += 1;

    str[j] = '\0';

    if (compressed_length) {
        *compressed_length = compressed_len;
    }

    return compressed_len;
}

int main() {
    char str[] = "AAAAABBBCCCCCCCCC";
    int compressed_length;

    int compressed_len = custom_compression(str, &compressed_length);

    printf("Original String: %s\n", str);
    printf("Compressed Length: %d\n", compressed_len);
    printf("Compressed String: %s\n", str);

    return 0;
}