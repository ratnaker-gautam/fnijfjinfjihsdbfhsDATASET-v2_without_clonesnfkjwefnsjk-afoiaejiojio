//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress the input string
char* compress(char* input) {
    int i, j;
    char* output = (char*)malloc(strlen(input) + 1); // Allocate memory for the output string
    output[0] = '\0'; // Initialize the output string with null character
    i = 0; // Initialize the index for the input string
    while (input[i]!= '\0') { // Loop through the input string until the end
        j = i + 1;
        while (input[j] == input[i] && input[j]!= '\0') { // Check for repeating characters
            j++;
        }
        sprintf(output + strlen(output), "%d%c", j - i, input[i]); // Add the compressed string to the output
        i = j; // Update the index for the input string
    }
    return output; // Return the compressed string
}

// Function to decompress the input string
char* decompress(char* input) {
    int i, j, count;
    char* output = (char*)malloc(strlen(input) + 1); // Allocate memory for the output string
    output[0] = '\0'; // Initialize the output string with null character
    i = 0; // Initialize the index for the input string
    while (input[i]!= '\0') { // Loop through the input string until the end
        if (input[i] >= '0' && input[i] <= '9') { // Check if the character is a number
            count = input[i] - '0'; // Convert the character to integer
            i++;
            while (count > 0 && input[i]!= '\0') { // Add the repeating character to the output
                output[strlen(output)] = input[i];
                count--;
                i++;
            }
        } else { // Add the non-repeating character to the output
            output[strlen(output)] = input[i];
            i++;
        }
    }
    return output; // Return the decompressed string
}

// Main function
int main() {
    char* input = "aaabbbbbcccddddeeeeeeeeee";
    char* compressed = compress(input);
    printf("Compressed string: %s\n", compressed);
    char* decompressed = decompress(compressed);
    printf("Decompressed string: %s\n", decompressed);
    return 0;
}