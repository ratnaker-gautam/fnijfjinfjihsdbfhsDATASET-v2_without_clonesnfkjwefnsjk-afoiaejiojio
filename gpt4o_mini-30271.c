//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256

// Morse code representation for the English alphabet and digits
char *morseCode[] = {
    ".-",   "-...", "-.-.", "-..",  ".",    "..-.", "--.", 
    "....", "..",   ".---", "-.-",  ".-..", "--",   "-.", 
    "---",  ".--.", "--.-", ".-.",  "...",  "-",    "..-", 
    "...-", ".--",  "-..-", "-.--", "--..", 
    "-----", ".----", "..---", "...--", "....-", 
    ".....", "-....", "--...", "---..", "----."
};

// Alphabet corresponding to Morse code
char alpha[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

// Function to convert text to Morse code
void textToMorseCode(char *input) {
    printf("Morse Code:\n");
    for (int i = 0; input[i] != '\0'; i++) {
        char upperChar = toupper(input[i]);
        char *morseChar = NULL;

        // Find the Morse code for the current character
        if (upperChar >= 'A' && upperChar <= 'Z') {
            morseChar = morseCode[upperChar - 'A'];
        } else if (upperChar >= '0' && upperChar <= '9') {
            morseChar = morseCode[upperChar - '0' + 26]; // Adjust index for numbers
        } else if (upperChar == ' ') {
            printf(" / "); // Use / to denote space in Morse code
            continue; 
        } else {
            continue; // Skip unsupported characters
        }

        // Print the Morse code for the character
        printf("%s ", morseChar);
    }
    printf("\n");
}

// Main function
int main() {
    char input[MAX_INPUT];
    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter your text (up to %d characters):\n", MAX_INPUT - 1);
    
    // Get user input
    fgets(input, MAX_INPUT, stdin);
    
    // Remove trailing newline character
    input[strcspn(input, "\n")] = 0;

    // Call the function to convert to Morse code
    textToMorseCode(input);

    return 0;
}