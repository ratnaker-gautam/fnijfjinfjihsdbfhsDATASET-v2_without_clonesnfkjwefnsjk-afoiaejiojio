//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAGIC_NUMBER 0xCAFEBEAD

void compress(char *input, int len) {
    int i, j, k;
    char c;
    int count[256];
    int left[256];
    int right[256];

    // Initialize count and left/right arrays
    for (i = 0; i < 256; i++) {
        count[i] = 0;
        left[i] = -1;
        right[i] = -1;
    }

    // Loop through the input string
    for (i = 0; i < len; i++) {
        c = input[i];

        // If the character is not a repeat, increment the count for this character
        if (c != ' ') {
            count[c]++;
        }

        // If the character is a repeat, update the left and right pointers
        if (count[c] > 1) {
            left[c] = i - 1;
            right[c] = i + 1;
        }
    }

    // Compress the input string
    for (i = 0; i < 256; i++) {
        if (count[i] > 1) {
            // If the character is a repeat, compress it
            for (j = left[i]; j <= right[i]; j++) {
                input[j] = MAGIC_NUMBER;
            }
        }
    }
}

int main() {
    char input[] = "The quick brown fox jumps over the lazy dog";
    int len = strlen(input);

    compress(input, len);

    printf("Compressed string: ");
    for (int i = 0; i < len; i++) {
        printf("%c", input[i]);
    }
    printf("\n");

    return 0;
}