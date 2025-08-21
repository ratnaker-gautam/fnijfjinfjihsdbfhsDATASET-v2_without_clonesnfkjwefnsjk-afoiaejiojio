//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT 100

// Morse code representation for letters and digits
const char *morseCode[] = {
    ".-", "-...", "-.", "-..", ".",    // A, B, C, D, E
    "..-.", "--.", "....", "..", ".---", // F, G, H, I, J
    "-.-", ".-..", "--", "-.", "---",   // K, L, M, N, O
    ".--.", "--.-", ".-.", "...", "-",  // P, Q, R, S, T
    "..-", "...-", ".--", "-..-", "-.--", // U, V, W, X, Y
    "--.."            // Z
};

// Function to convert alphabet characters to Morse code
void textToMorse(char *text) {
    int i;
    for (i = 0; text[i] != '\0'; i++) {
        char ch = toupper(text[i]); // Convert to uppercase for consistency
        if (ch >= 'A' && ch <= 'Z') {
            // Print the Morse code for the letter
            printf("%s ", morseCode[ch - 'A']);
        } else if (ch >= '0' && ch <= '9') {
            // Convert numbers to Morse code
            const char *morseNumbers[] = {
                "-----", ".----", "..---", "...--", "....-", // 0, 1, 2, 3, 4
                ".....", "-....", "--...", "---..", "----."  // 5, 6, 7, 8, 9
            };
            printf("%s ", morseNumbers[ch - '0']);
        } else if (ch == ' ') {
            // Add a space for word separation
            printf("/ ");
        }
    }
    printf("\n"); // New line at the end
}

int main() {
    char inputText[MAX_INPUT];

    printf("Welcome to the Morse Code Converter! 🎉\n");
    printf("Enter your text (max %d characters):\n", MAX_INPUT-1);

    // Get user input
    fgets(inputText, sizeof(inputText), stdin);
    // Remove the newline character at the end
    inputText[strcspn(inputText, "\n")] = 0;

    // Display the original text
    printf("\nYour input is: \"%s\"\n", inputText);
    printf("Here's your text in Morse code:\n");
    
    // Convert and display Morse code
    textToMorse(inputText);

    printf("\nThank you for using the Morse Code Converter! 🚀\n");
    return 0;
}