//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100
#define MORSE_CODE_SIZE 36

// Morse code representations for A-Z and 0-9
const char *morse[] = {
    ".-", "-...", "-.-.", "-..", ".", 
    "..-.", "--.", "....", "..", ".---", 
    "-.-", ".-..", "--", "-.", "---", 
    ".--.", "--.-", ".-.", "...", "-", 
    "..-", "...-", ".--", "-..-", "-.--", 
    "--..",  // A-Z (0-25)
    "-----", ".----", "..---", "...--", 
    "....-", ".....", "-....", "--...", 
    "---..", "----."  // 0-9 (26-35)
};

// Function to convert text to Morse Code
void textToMorse(const char *input) {
    printf("Morse Code:\n");
    for (int i = 0; input[i] != '\0'; i++) {
        char ch = toupper(input[i]);
        if (ch >= 'A' && ch <= 'Z') {
            printf("%s ", morse[ch - 'A']); // A-Z map
        } else if (ch >= '0' && ch <= '9') {
            printf("%s ", morse[ch - '0' + 26]); // 0-9 map
        } else if (ch == ' ') {
            printf("/ "); // Space in Morse
        } else {
            printf("  "); // Unknown characters represented by empty space
        }
    }
    printf("\n");
}

// Main function to run the program
int main() {
    char input[MAX_INPUT_LENGTH];

    // Getting user input
    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter text (max %d characters):\n", MAX_INPUT_LENGTH - 1);
    
    // Read input string
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character from the input if present
        input[strcspn(input, "\n")] = 0;
        
        // Convert input text to Morse Code
        textToMorse(input);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}