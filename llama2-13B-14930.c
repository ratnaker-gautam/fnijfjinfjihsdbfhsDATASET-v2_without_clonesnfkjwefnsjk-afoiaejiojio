//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_INPUT_LENGTH 256
#define MAX_OUTPUT_LENGTH 256

// Function to convert binary to text
void binary_to_text(char* binary, char* text) {
    int i, j;
    for (i = 0, j = 0; binary[i] != '\0'; i++) {
        if (binary[i] == '1') {
            text[j] = '0' + (j % 2);
        } else {
            text[j] = '1' + (j % 2);
        }
        j++;
    }
    text[j] = '\0';
}

// Function to convert text to binary
void text_to_binary(char* text, char* binary) {
    int i, j;
    for (i = 0, j = 0; text[i] != '\0'; i++) {
        if (text[i] == '0') {
            binary[j] = '0';
        } else {
            binary[j] = '1';
        }
        j++;
    }
    binary[j] = '\0';
}

int main() {
    char binary[MAX_INPUT_LENGTH];
    char text[MAX_OUTPUT_LENGTH];

    // Prompt user for binary input
    printf("Enter a binary number: ");
    fgets(binary, MAX_INPUT_LENGTH, stdin);

    // Convert binary to text
    binary_to_text(binary, text);

    // Print text output
    printf("Binary: %s\n", binary);
    printf("Text: %s\n", text);

    // Prompt user for text input
    printf("Enter a text string: ");
    fgets(text, MAX_OUTPUT_LENGTH, stdin);

    // Convert text to binary
    text_to_binary(text, binary);

    // Print binary output
    printf("Binary: %s\n", binary);
    printf("Text: %s\n", text);

    return 0;
}