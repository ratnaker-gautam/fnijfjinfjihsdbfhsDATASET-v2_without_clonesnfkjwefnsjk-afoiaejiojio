//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: lively
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 100

// Morse code mapping
const char *morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----." // 0-9
};

// Function to convert character to Morse code
const char* charToMorse(char c) {
    if (isalpha(c)) // Check if character is a letter
        return morseCode[toupper(c) - 'A'];
    else if (isdigit(c)) // Check if character is a digit
        return morseCode[c - '0' + 26]; // Adjust index for digits
    else // Non-alphanumeric characters
        return " "; // Space for unrecognized characters
}

// Function to convert text to Morse code
void textToMorse(const char *text) {
    printf("Morse Code: ");
    for (int i = 0; text[i] != '\0'; ++i) {
        const char* morseChar = charToMorse(text[i]);
        printf("%s ", morseChar);
    }
    printf("\n");
}

// Main function to get user input and convert it to Morse code
int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("=============================================\n");
    printf("Enter text (max %d characters): ", MAX_INPUT - 1);
    
    // Taking user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Removing newline character at the end, if present
        input[strcspn(input, "\n")] = '\0'; 
        printf("Your Input: %s\n", input);
        
        // Convert to Morse code
        textToMorse(input);
    } else {
        printf("Failed to read input. Please try again.\n");
    }

    return 0;
}