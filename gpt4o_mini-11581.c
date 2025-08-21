//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 256

// Function to compress a string using Run Length Encoding
void compress(const char *input, char *output) {
    int count;
    int length = strlen(input);
    int i, j = 0;

    for (i = 0; i < length; i++) {
        count = 1;

        // Count occurrences of the same character
        while (i < length - 1 && input[i] == input[i + 1]) {
            count++;
            i++;
        }

        // Store the character and its count in the output
        output[j++] = input[i];
        if (count > 1) {
            j += sprintf(output + j, "%d", count); // Using sprintf to format count
        }
    }
    output[j] = '\0'; // Null terminate the output string
}

// Function to decompress a string encoded by the above function
void decompress(const char *input, char *output) {
    int i = 0, j = 0;
    while (input[i]) {
        char ch = input[i++];
        // Append character to output
        output[j++] = ch;

        // If there's a number, repeat the character
        if (input[i] >= '0' && input[i] <= '9') {
            int count = 0;

            // Parse the number (one or more digits)
            while (input[i] >= '0' && input[i] <= '9') {
                count = count * 10 + (input[i] - '0');
                i++;
            }

            // Repeat the character 'count-1' times
            for (int k = 1; k < count; k++) {
                output[j++] = ch;
            }
        }
    }
    output[j] = '\0'; // Null terminate the output string
}

int main() {
    char input[MAX], compressed[MAX], decompressed[MAX];

    // Read input from the user
    printf("Enter a string to compress: ");
    fgets(input, MAX, stdin);
    
    // Remove newline character from fgets
    input[strcspn(input, "\n")] = 0;

    // Compress the input string
    compress(input, compressed);
    
    // Display the compressed string
    printf("Compressed: %s\n", compressed);

    // Decompress the string
    decompress(compressed, decompressed);

    // Display the decompressed string
    printf("Decompressed: %s\n", decompressed);

    // Validate that decompressed string matches the original
    if (strcmp(input, decompressed) == 0) {
        printf("Success: Original and decompressed strings match.\n");
    } else {
        printf("Error: Original and decompressed strings do not match.\n");
    }

    return 0;
}