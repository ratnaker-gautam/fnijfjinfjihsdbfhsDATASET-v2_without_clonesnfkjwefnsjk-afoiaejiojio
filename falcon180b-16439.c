//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

// Function to compress the input string using run-length encoding
void compress(char* input, char* output) {
    int i = 0, j = 0;
    char current_char = input[i];
    int count = 1;

    // Iterate through the input string
    while (current_char!= '\0') {
        // If the current character is the same as the previous one, increment the count
        if (i > 0 && current_char == input[i - 1]) {
            count++;
        }
        // Otherwise, write the current character and its count to the output string
        else {
            output[j] = current_char;
            output[j + 1] = count;
            j += 2;
            i++;
            count = 1;
        }

        // Move to the next character in the input string
        current_char = input[i];
    }

    // Write the last character and its count to the output string
    output[j] = current_char;
    output[j + 1] = count;
    j += 2;

    // Add a null terminator to the output string
    output[j] = '\0';
}

// Function to decompress the input string using run-length encoding
void decompress(char* input, char* output) {
    int i = 0, j = 0;
    char current_char = input[i];
    int count = input[i + 1];

    // Iterate through the input string
    while (current_char!= '\0') {
        // Write the current character to the output string multiple times
        for (int k = 0; k < count; k++) {
            output[j] = current_char;
            j++;
        }

        // Move to the next character in the input string
        i += 2;
        current_char = input[i];
        count = input[i + 1];
    }

    // Add a null terminator to the output string
    output[j] = '\0';
}

// Main function to test the compression and decompression functions
int main() {
    char input[] = "aaabbbbbcc";
    char compressed_input[100];
    char decompressed_input[100];

    compress(input, compressed_input);
    printf("Compressed input: %s\n", compressed_input);

    decompress(compressed_input, decompressed_input);
    printf("Decompressed input: %s\n", decompressed_input);

    return 0;
}