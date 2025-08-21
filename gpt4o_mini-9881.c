//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void runLengthEncoding(const char *inputStr, char *outputStr) {
    int length = strlen(inputStr);
    int count;
    int index = 0; // Index for the output string

    for (int i = 0; i < length; i++) {
        // Count occurrences of current character
        count = 1;
        while (i < length - 1 && inputStr[i] == inputStr[i + 1]) {
            count++;
            i++; // Move to the next character
        }

        // Store character and its count in the output string
        outputStr[index++] = inputStr[i];
        outputStr[index++] = count + '0'; // Convert count to character
    }
    outputStr[index] = '\0'; // Null terminate the string
}

int main() {
    // Buffer for input and output strings
    char inputStr[100];
    char *outputStr = (char *)malloc(200 * sizeof(char)); // Allocate memory for the output

    if (outputStr == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    printf("Enter a string to compress: ");
    fgets(inputStr, sizeof(inputStr), stdin);
    
    // Remove the newline character from input string, if any
    inputStr[strcspn(inputStr, "\n")] = 0;

    // Call the RLE compression function
    runLengthEncoding(inputStr, outputStr);
    
    printf("Original String: %s\n", inputStr);
    printf("Compressed String: %s\n", outputStr);
    
    // Free allocated memory
    free(outputStr);
    
    return 0;
}