//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to convert characters to "Cat Language"
char catifyChar(char c) {
    // A simple transformation to mimic a cat style language
    if (isalpha(c)) {
        return (char)((c + 3) % 26 + (isupper(c) ? 'A' : 'a'));
    }
    return c;
}

// Function to convert a word into Cat Language
void translateToCatLanguage(char *input, char *output) {
    int i;
    for (i = 0; input[i] != '\0'; i++) {
        output[i] = catifyChar(input[i]);
    }
    output[i] = '\0'; // Null-terminate the output string
}

// Main function
int main() {
    char input[100];
    char output[100];
    
    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a sentence to be translated (or type 'exit' to quit):\n");
    
    while (1) {
        // Read user input
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character if present
        input[strcspn(input, "\n")] = '\0';

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Cat Language Translator. Meow!\n");
            break;
        }
        
        // Translate to Cat Language
        translateToCatLanguage(input, output);
        
        // Output the translated result
        printf("In Cat Language: %s\n", output);
        
        // Optionally, add a slight delay for effect
        for (int j = 0; j < 5; j++) {
            printf("Purr...");
            fflush(stdout);
            usleep(500000); // Sleep for half a second (500ms)
        }

        printf("\n");
    }

    return 0;
}