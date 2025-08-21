//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define REPEAT_THRESHOLD 3

void compress(char *input, char *output) {
    int i, j, k, repeat;
    char current;
    char previous;
    char next;
    char repeat_count[256];

    // Initialize repeat count array
    for (i = 0; i < 256; i++) {
        repeat_count[i] = 0;
    }

    // Loop through the input string
    for (i = 0; input[i] != '\0'; i++) {
        current = input[i];

        // Check if the current character is a repeat
        for (j = i - 1; j >= 0; j--) {
            previous = input[j];
            if (previous == current) {
                // Increment repeat count
                repeat_count[current]++;

                // If the repeat count exceeds the threshold, compress the repeat
                if (repeat_count[current] > REPEAT_THRESHOLD) {
                    // Compress the repeat
                    for (k = j; k < i; k++) {
                        next = input[k];
                        if (next == current) {
                            // Replace the repeat with a single character
                            input[k] = current;
                            repeat_count[current]--;
                            break;
                        }
                    }
                }
                break;
            }
        }
    }

    // Copy the compressed output to the output string
    for (i = 0; input[i] != '\0'; i++) {
        output[i] = input[i];
    }
}

int main() {
    char input[] = "The quick brown fox jumps over the lazy dog";
    char output[1024];

    compress(input, output);

    printf("Compressed string: %s\n", output);

    return 0;
}