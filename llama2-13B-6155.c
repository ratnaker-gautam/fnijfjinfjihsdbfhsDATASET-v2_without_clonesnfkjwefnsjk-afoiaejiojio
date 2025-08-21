//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define REPLACEMENT_CHAR '!'

void compression_algorithm(char *input, int input_length, char *output, int *output_length);

int main() {
    char input[MAX_LENGTH] = "The quick brown fox jumps over the lazy dog!";
    int input_length = strlen(input);
    char output[MAX_LENGTH];
    int output_length = 0;

    compression_algorithm(input, input_length, output, &output_length);

    printf("Original: %s\n", input);
    printf("Compressed: %s\n", output);

    return 0;
}

void compression_algorithm(char *input, int input_length, char *output, int *output_length) {
    int i, j, k;
    char temp[2];
    int remaining = input_length;

    // Step 1: Replace consecutive identical characters with a single character
    for (i = 0; i < input_length; i++) {
        if (remaining > 1) {
            for (j = i + 1; j < input_length; j++) {
                if (input[j] == input[i]) {
                    temp[0] = input[i];
                    temp[1] = input[j];
                    input[i] = temp[0];
                    input[j] = temp[1];
                    remaining--;
                    break;
                }
            }
        }
    }

    // Step 2: Replace strings of characters with a single character
    for (i = 0; i < input_length; i++) {
        if (remaining > 1) {
            for (j = i + 1; j < input_length; j++) {
                if (strchr("aeiou", input[j]) != NULL) {
                    temp[0] = input[i];
                    temp[1] = input[j];
                    input[i] = temp[0];
                    input[j] = temp[1];
                    remaining--;
                    break;
                }
            }
        }
    }

    // Step 3: Replace vowels with a single character
    for (i = 0; i < input_length; i++) {
        if (remaining > 1) {
            if (strchr("aeiou", input[i]) != NULL) {
                input[i] = REPLACEMENT_CHAR;
                remaining--;
            }
        }
    }

    // Step 4: Compress remaining characters with run-length encoding
    for (i = 0; i < input_length; i++) {
        if (remaining > 1) {
            if (input[i] == REPLACEMENT_CHAR) {
                int count = 1;
                while (i + count < input_length && input[i + count] == REPLACEMENT_CHAR) {
                    count++;
                }
                input[i] = count;
                remaining -= count;
            } else {
                remaining--;
            }
        }
    }

    *output_length = strlen(input);
    strcpy(output, input);
}