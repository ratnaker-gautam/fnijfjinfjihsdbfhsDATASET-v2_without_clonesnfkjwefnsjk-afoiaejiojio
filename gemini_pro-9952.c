//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom compression algorithm
int compress(char *input, char *output) {
    // Check if inputs are valid
    if (input == NULL || output == NULL) return -1;

    int input_length = strlen(input);
    int output_length = 0;

    // Compress input string by counting consecutive character repetitions
    int count = 1;
    char prev = input[0];
    for (int i = 1; i < input_length; i++) {
        if (input[i] == prev) {
            count++;
        } else {
            // Write compressed character and repetition count
            output[output_length++] = prev;
            output[output_length++] = count + '0';

            // Reset counter for next character
            count = 1;
            prev = input[i];
        }
    }

    // Write last compressed character and repetition count
    output[output_length++] = prev;
    output[output_length++] = count + '0';

    return output_length;
}

int main() {
    // Input string to be compressed
    char input[] = "AAABBBCCCDDDDEEEE";

    // Output buffer to store compressed string
    char output[100];

    // Compress input string
    int output_length = compress(input, output);

    // Print compressed string
    printf("Compressed String: %s (%d bytes)\n", output, output_length);

    return 0;
}