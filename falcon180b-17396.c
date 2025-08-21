//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress the input string using Run Length Encoding (RLE)
void compress(char* input, char* output) {
    int i = 0, j = 0;
    while (input[i]) {
        if (i > 0 && input[i] == input[i - 1]) {
            int count = 1;
            while (i < strlen(input) - 1 && input[i] == input[i + 1]) {
                count++;
                i++;
            }
            sprintf(output + j, "%d%c", count, input[i]);
            j += strlen(output + j);
            i++;
        } else {
            output[j++] = input[i++];
        }
    }
    output[j] = '\0';
}

// Function to decompress the compressed string back to its original form
void decompress(char* input, char* output) {
    int i = 0, j = 0;
    while (input[i]) {
        if (isdigit(input[i])) {
            int count = input[i] - '0';
            while (count-- > 0 && i < strlen(input)) {
                output[j++] = input[i++];
            }
        } else {
            output[j++] = input[i++];
        }
    }
    output[j] = '\0';
}

int main() {
    char input[1000], output[10000];

    // Example input string
    strcpy(input, "aaabbbbbcc");

    // Compress the input string
    compress(input, output);
    printf("Compressed string: %s\n", output);

    // Decompress the compressed string back to its original form
    char decompressed[1000];
    decompress(output, decompressed);
    printf("Decompressed string: %s\n", decompressed);

    return 0;
}