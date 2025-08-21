//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to compress the input string using RLE algorithm
void compress(char* input, char* output) {
    int i, j, count = 1;
    char current_char = input[0];

    output[0] = current_char;
    i = 1;

    while (i < strlen(input)) {
        if (input[i] == current_char) {
            count++;
        } else {
            if (count > 1) {
                sprintf(output + strlen(output), "%d%c", count, current_char);
            }
            current_char = input[i];
            count = 1;
        }
        i++;
    }

    if (count > 1) {
        sprintf(output + strlen(output), "%d%c", count, current_char);
    }

    output[strlen(output)] = '\0';
}

// Function to decompress the compressed string back to its original form
void decompress(char* input, char* output) {
    int i = 0, j = 0;

    while (input[i]) {
        if (isdigit(input[i])) {
            int count = input[i] - '0';
            while (count-- && input[i]) {
                output[j++] = input[i++];
            }
        } else {
            output[j++] = input[i++];
        }
    }

    output[j] = '\0';
}

int main() {
    char input[1000], output[1000];

    printf("Enter a string to compress: ");
    fgets(input, 1000, stdin);
    compress(input, output);
    printf("Compressed string: %s\n", output);

    char decompressed_input[1000];
    strcpy(decompressed_input, output);
    decompress(decompressed_input, output);
    printf("Decompressed string: %s\n", output);

    return 0;
}