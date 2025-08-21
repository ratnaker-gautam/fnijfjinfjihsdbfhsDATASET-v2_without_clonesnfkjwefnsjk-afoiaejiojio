//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

// Function to compress a string using Run Length Encoding
void compress(char* input, int* output, int* length) {
    int count = 1;
    int i = 0;
    int j = 0;
    int k = 0;

    while (i < strlen(input) - 1) {
        if (input[i] == input[i+1]) {
            count++;
        } else {
            if (count > 1) {
                output[k++] = count;
                output[k++] = input[i];
                count = 1;
            } else {
                output[k++] = input[i];
                output[k++] = input[i+1];
                count = 2;
            }
            i++;
        }
    }
    if (count > 1) {
        output[k++] = count;
        output[k++] = input[i];
    } else {
        output[k++] = input[i];
        output[k++] = input[i+1];
    }
    *length = k+2;
}

// Function to decompress a string using Run Length Decoding
void decompress(char* input, char* output, int* length) {
    int i = 0;
    int j = 0;
    int k = 0;

    while (i < *length - 1) {
        int count = input[i];
        i++;
        int index = i;
        while (count--) {
            output[k++] = input[index];
            index++;
        }
    }
    output[k++] = input[i];
    output[k++] = input[i+1];
    k = 0;
}

int main() {
    char input[] = "AAAAABBBCCCCCC";
    char output[strlen(input)];
    int length = strlen(input);
    int* compressed = malloc(length);
    compress(input, compressed, &length);
    decompress(compressed, output, &length);
    printf("Original: %s\n", input);
    printf("Compressed: %s\n", output);
    free(compressed);
    return 0;
}