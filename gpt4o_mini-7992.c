//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024
#define CAT_MEOW "meow"
#define CAT_PURR "purr"

// Function to translate the given text to Cat Language
void translateToCatLanguage(const char *input, char *output) {
    char *ptr = output;
    for (int i = 0; i < strlen(input); i++) {
        char currentChar = input[i];
        
        // If character is a vowel, append "meow"
        if (currentChar == 'a' || currentChar == 'e' || 
            currentChar == 'i' || currentChar == 'o' || 
            currentChar == 'u' || currentChar == 'A' || 
            currentChar == 'E' || currentChar == 'I' || 
            currentChar == 'O' || currentChar == 'U') {
            strcpy(ptr, CAT_MEOW);
            ptr += strlen(CAT_MEOW);
        }
        // If character is a consonant, append "purr" followed by the consonant
        else if ((currentChar >= 'b' && currentChar <= 'z') || 
                 (currentChar >= 'B' && currentChar <= 'Z')) {
            strcpy(ptr, CAT_PURR);
            ptr += strlen(CAT_PURR);
            *ptr = currentChar; // Add the consonant itself
            ptr++;
        }
        // Append any other character (including spaces) as it is
        else {
            *ptr = currentChar;
            ptr++;
        }
    }
    *ptr = '\0'; // Null-terminate the output string
}

int main() {
    char input[BUFFER_SIZE];
    char output[BUFFER_SIZE * 5]; // Output buffer can be larger to accommodate the additions

    printf("Welcome to the Cat Language Translator!\n");
    printf("Please enter a sentence for meow translation:\n");
    
    // Getting user input
    if (fgets(input, BUFFER_SIZE, stdin) != NULL) {
        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;
        
        // Translate to Cat Language
        translateToCatLanguage(input, output);
        
        // Display the translated output
        printf("Cat Translation: %s\n", output);
    } else {
        printf("Sorry, unable to read your input.\n");
    }
    
    printf("Thanks for playing with Cat Language! Bye-bye!\n");
    return 0;
}