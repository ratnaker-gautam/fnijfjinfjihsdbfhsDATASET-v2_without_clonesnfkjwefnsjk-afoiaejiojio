//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// LZW encoding function
int encodeLZW(char *input, int inputLength, char *output) {
    int state = 0;
    int outputLength = 0;
    int i;
    int j;

    // Initialize output string with a null terminator
    output[outputLength++] = '\0';

    // Encode input string
    for (i = 0; i < inputLength; i++) {
        if (state == 0) {
            // Add character to output
            output[outputLength++] = input[i];
            // Update state
            state = 1;
        } else {
            // Look for matching character in output
            for (j = 0; j < outputLength; j++) {
                if (output[j] == input[i]) {
                    // Found match, update state
                    state = j;
                    break;
                }
            }
            // If no match found, add character to output
            if (state == 0) {
                output[outputLength++] = input[i];
                // Update state
                state = 1;
            }
        }
    }

    // Return length of output string
    return outputLength;
}

// LZW decoding function
int decodeLZW(char *input, int inputLength, char *output) {
    int state = 0;
    int i;

    // Initialize output string with a null terminator
    output[0] = '\0';

    // Decode input string
    for (i = 0; i < inputLength; i++) {
        if (state == 0) {
            // Add character to output
            output[i] = input[i];
            // Update state
            state = 1;
        } else {
            // Look for matching character in output
            int j;
            for (j = 0; j < i; j++) {
                if (output[j] == input[i]) {
                    // Found match, update state
                    state = j;
                    break;
                }
            }
            // If no match found, add character to output
            if (state == 0) {
                output[i] = input[i];
                // Update state
                state = 1;
            }
        }
    }

    // Return length of output string
    return i;
}

int main() {
    char input[] = "hello world";
    int inputLength = strlen(input);
    char output[inputLength];
    char encoded[inputLength];

    // Encode input string
    encodeLZW(input, inputLength, encoded);
    printf("Encoded string: %s\n", encoded);

    // Decode encoded string
    decodeLZW(encoded, inputLength, output);
    printf("Decoded string: %s\n", output);

    return 0;
}