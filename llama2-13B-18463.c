//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAGIC_NUMBER 0xDEADBEEF
#define MAX_STRING_LENGTH 1024

void compress(char* input, char* output);
void decompress(char* compressed, char* output);

int main() {
    char input[] = "The quick brown fox jumps over the lazy dog";
    char compressed[1024];
    char output[1024];

    compress(input, compressed);
    decompress(compressed, output);

    printf("Input: %s\n", input);
    printf("Compressed: %s\n", compressed);
    printf("Output: %s\n", output);

    return 0;
}

void compress(char* input, char* output) {
    int i, j, k;
    int count = 0;
    char letter;

    // Step 1: Replace each letter with its frequency-weighted index
    for (i = 0; i < strlen(input); i++) {
        letter = input[i];
        count += 1;
        if (count == 1) {
            output[i] = letter;
        } else if (count > 1) {
            output[i] = (letter - 'a') + 'A';
        }
    }

    // Step 2: Replace runs of identical letters with a single letter
    for (i = 0; i < strlen(output); i++) {
        letter = output[i];
        j = i + 1;
        while (j < strlen(output) && output[j] == letter) {
            j++;
            count++;
        }
        if (count > 1) {
            output[i] = letter;
        }
    }

    // Step 3: Add a magic number to the compressed string
    output[strlen(output) - 1] = MAGIC_NUMBER;
}

void decompress(char* compressed, char* output) {
    int i, j, k;
    int count = 0;
    char letter;

    // Step 1: Remove the magic number
    if (compressed[strlen(compressed) - 1] == MAGIC_NUMBER) {
        compressed[strlen(compressed) - 1] = '\0';
    }

    // Step 2: Replace each letter with its frequency-weighted index
    for (i = 0; i < strlen(compressed); i++) {
        letter = compressed[i];
        count += 1;
        if (count == 1) {
            output[i] = letter;
        } else if (count > 1) {
            output[i] = (letter - 'A') + 'a';
        }
    }

    // Step 3: Remove runs of identical letters
    for (i = 0; i < strlen(output); i++) {
        letter = output[i];
        j = i + 1;
        while (j < strlen(output) && output[j] == letter) {
            j++;
            count++;
        }
        if (count > 1) {
            output[i] = letter;
        }
    }
}