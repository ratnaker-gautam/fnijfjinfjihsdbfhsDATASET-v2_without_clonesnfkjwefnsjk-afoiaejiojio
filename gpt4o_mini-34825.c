//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256
#define MAX_OUTPUT 512

// Function to transform the English word to Alien language
void transform_to_alien(const char *input, char *output) {
    int i, j = 0;
    int len = strlen(input);

    for (i = 0; i < len; i++) {
        // Convert letters to uppercase
        char ch = toupper(input[i]);
        
        // Transformation rules to convert English to Alien
        switch (ch) {
            case 'A': output[j++] = 'Z'; break;
            case 'B': output[j++] = 'Y'; break;
            case 'C': output[j++] = 'X'; break;
            case 'D': output[j++] = 'W'; break;
            case 'E': output[j++] = 'V'; break;
            case 'F': output[j++] = 'U'; break;
            case 'G': output[j++] = 'T'; break;
            case 'H': output[j++] = 'S'; break;
            case 'I': output[j++] = 'R'; break;
            case 'J': output[j++] = 'Q'; break;
            case 'K': output[j++] = 'P'; break;
            case 'L': output[j++] = 'O'; break;
            case 'M': output[j++] = 'N'; break;
            case 'N': output[j++] = 'M'; break;
            case 'O': output[j++] = 'L'; break;
            case 'P': output[j++] = 'K'; break;
            case 'Q': output[j++] = 'J'; break;
            case 'R': output[j++] = 'I'; break;
            case 'S': output[j++] = 'H'; break;
            case 'T': output[j++] = 'G'; break;
            case 'U': output[j++] = 'F'; break;
            case 'V': output[j++] = 'E'; break;
            case 'W': output[j++] = 'D'; break;
            case 'X': output[j++] = 'C'; break;
            case 'Y': output[j++] = 'B'; break;
            case 'Z': output[j++] = 'A'; break;
            case ' ' : output[j++] = ' '; // Keep spaces
            default: 
                if (isalnum(ch)) {
                    output[j++] = '*'; // Replace all other characters with '*'
                }
                break;
        }
    }
    output[j] = '\0'; // Null terminate the output string
}

int main() {
    char input[MAX_INPUT];
    char output[MAX_OUTPUT];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence in English (type 'exit' to quit):\n");

    while (1) {
        // Get user input
        printf(">> ");
        fgets(input, MAX_INPUT, stdin);

        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcasecmp(input, "exit") == 0) {
            printf("Exiting the translator... Goodbye Earthling!\n");
            break;
        }

        // Transforming the input
        transform_to_alien(input, output);
        
        // Displaying the output
        printf("Alien Language: %s\n", output);
    }

    return 0;
}