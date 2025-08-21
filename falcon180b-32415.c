//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// function to compress the input string using run-length encoding
char* compress(char* input) {
    int i = 0, j = 0, count = 1;
    char* output = (char*)malloc(strlen(input) * 2 + 1); // allocate memory for the output string
    output[0] = '\0'; // initialize the output string with a null character

    // iterate over the input string
    while (input[i]) {
        // if the current character is the same as the previous one
        if (i > 0 && input[i] == input[i-1]) {
            // increment the count of consecutive occurrences
            count++;
        } else {
            // reset the count if the current character is different
            count = 1;

            // append the current character and its count to the output string
            strcat(output, &input[i]);
            strcat(output, &count);
        }

        i++;
    }

    return output;
}

// function to decompress the compressed string using run-length encoding
char* decompress(char* input) {
    int i = 0, j = 0, count = 0;
    char* output = (char*)malloc(strlen(input) * 2 + 1); // allocate memory for the output string
    output[0] = '\0'; // initialize the output string with a null character

    // iterate over the compressed string
    while (input[i]) {
        // if the current character is a digit
        if (input[i] >= '0' && input[i] <= '9') {
            // increment the count of consecutive occurrences
            count = count * 10 + (input[i] - '0');
        } else {
            // append the current character to the output string
            strcat(output, &input[i]);

            // append the current character as many times as specified by the count
            for (j = 0; j < count; j++) {
                strcat(output, &input[i]);
            }

            count = 1;
        }

        i++;
    }

    return output;
}

int main() {
    char* input = "aaabbbbbcc";
    char* compressed = compress(input);
    char* decompressed = decompress(compressed);

    printf("Input string: %s\n", input);
    printf("Compressed string: %s\n", compressed);
    printf("Decompressed string: %s\n", decompressed);

    return 0;
}