//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

// Function to compress input string using RLE (Run Length Encoding)
char* compress(char* input) {
    int count = 1;
    char* output = malloc(sizeof(char) * strlen(input));
    int pos = 0;

    while (*(input + pos)!= '\0') {
        if (*(input + pos) == *(input + pos - 1)) {
            count++;
            if (count > 10) {
                sprintf(output + pos, "%c%d", *(input + pos), count);
                count = 1;
            }
        } else {
            sprintf(output + pos, "%c%d", *(input + pos), count);
            pos++;
            count = 1;
        }
    }
    sprintf(output + pos, "%c%d", *(input + pos), count);

    return output;
}

// Function to decompress compressed string using RLE
char* decompress(char* input) {
    int count = 0;
    char* output = malloc(sizeof(char) * strlen(input));
    int pos = 0;

    while (*(input + pos)!= '\0') {
        if (input[pos]!= '\0') {
            sprintf(output + pos, "%c", input[pos]);
            pos++;
        } else {
            count = atoi(input + pos);
            pos += 2;

            for (int i = 0; i < count; i++) {
                sprintf(output + pos, "%c", input[pos]);
                pos++;
            }
        }
    }

    return output;
}

int main() {
    char* input = "aaabbbcccddd";
    char* compressed = compress(input);
    printf("Compressed string: %s\n", compressed);
    free(compressed);
    compressed = decompress(compressed);
    printf("Decompressed string: %s\n", compressed);
    free(compressed);
    return 0;
}