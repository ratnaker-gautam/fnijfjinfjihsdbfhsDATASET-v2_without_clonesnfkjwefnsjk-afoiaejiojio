//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress the given string
void compress(char* input, char* output) {
    int i = 0, j = 0;
    char current_char;
    char count = 1;

    while (*(input + i)!= '\0') {
        current_char = *(input + i);
        // Check if the current character is the same as the previous one
        if (i > 0 && current_char == *(input + i - 1)) {
            count++;
        } else {
            // Write the character and its count to the output string
            *(output + j) = current_char;
            *(output + j + 1) = (char)count;
            j += 2;
            count = 1;
        }
        i++;
    }
    // Write the last character and its count to the output string
    *(output + j) = *(input + i - 1);
    *(output + j + 1) = (char)count;
    j += 2;
    // Add a null terminator to the output string
    *(output + j) = '\0';
}

// Function to decompress the given string
void decompress(char* input, char* output) {
    int i = 0, j = 0;
    char current_char;
    char count = 1;

    while (*(input + i)!= '\0') {
        current_char = *(input + i);
        if (*(input + i + 1)!= '\0') {
            // Check if the current character is a single character or a repeated character
            if (*(input + i + 1) == (char)count) {
                count++;
            } else {
                // Write the character to the output string
                for (int k = 0; k < count; k++) {
                    *(output + j) = current_char;
                    j++;
                }
                count = *(input + i + 1);
            }
        } else {
            // Write the character to the output string
            for (int k = 0; k < count; k++) {
                *(output + j) = current_char;
                j++;
            }
            break;
        }
        i += 2;
    }
    // Add a null terminator to the output string
    *(output + j) = '\0';
}

int main() {
    char input[100] = "aaabbbbbbbcccccccccddddddddddeeeeeeeeee";
    char output[200];
    compress(input, output);
    printf("Compressed string: %s\n", output);
    decompress(output, input);
    printf("Decompressed string: %s\n", input);
    return 0;
}