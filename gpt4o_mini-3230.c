//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: genius
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1024

// Morse code representation of the characters
const char *morseCode[36] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", 
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", 
    "..-", "...-", ".--", "-..-", "-.--", "--..", "-----", ".----", "..---", 
    "...--", "....-", ".....", "-....", "--...", "---..", "----."
};

// Function to get the Morse code for a given character
const char* getMorse(char c) {
    if (isdigit(c)) {
        return morseCode[c - '0' + 26]; // Numbers are mapped starting after letters
    } else if (isalpha(c)) {
        return morseCode[tolower(c) - 'a']; // Convert to lowercase for indexing
    }
    return NULL; // Return NULL for unsupported characters
}

// Main function to interact with the user
int main() {
    char input[MAX_LENGTH];
    printf("Welcome to the Text to Morse Code Converter!\n");
    
    // Prompt the user for input
    printf("Enter your text (type 'exit' to quit): ");
    
    while (1) {
        // Read a line of text from the user
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove the newline character added by fgets
        input[strcspn(input, "\n")] = 0; 
        
        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Morse code converter. Goodbye!\n");
            break;
        }
        
        // Convert to Morse code
        printf("Morse Code:\n");
        for (int i = 0; i < strlen(input); i++) {
            const char *morse = getMorse(input[i]);
            if (morse) {
                printf("%s ", morse); // Print the Morse code and space
            } else {
                printf("/ "); // Print a slash for unsupported characters
            }
        }
        printf("\n\nEnter your text (type 'exit' to quit): ");
    }
    
    return 0;
}