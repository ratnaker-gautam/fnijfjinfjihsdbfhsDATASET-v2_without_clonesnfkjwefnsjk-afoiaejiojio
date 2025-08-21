//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Define Morse code for alphabets and digits
char *morseCode[] = {
    ".-", "-...", "-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-",
    ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-",
    ".--", "-..-", "-.--", "--..",      // A-Z
    "-----", ".----", "..---", "...--", "....-", 
    ".....", "-....", "--...", "---..", "----."  // 0-9
};

// Corresponding characters for Morse code index
char lettersAndDigits[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

// Function to convert text to Morse code
void textToMorse(const char *text) {
    int length = strlen(text);
    printf("Morse Code:\n");
    
    for (int i = 0; i < length; i++) {
        char current = toupper(text[i]);
        if (current >= 'A' && current <= 'Z') {
            // Print corresponding morse code
            printf("%s ", morseCode[current - 'A']);
        } else if (current >= '0' && current <= '9') {
            // Print corresponding morse code for digits
            printf("%s ", morseCode[current - '0' + 26]);
        } else if (current == ' ') {
            // Handle space
            printf("  "); // Add space between words in morse code
        } else {
            printf("? "); // Unknown characters
        }
    }
    printf("\n");
}

// Function to get user input
void getUserInput(char *buffer, int maxLength) {
    printf("Enter text to convert to Morse code (max %d characters): ", maxLength - 1);
    if (fgets(buffer, maxLength, stdin) != NULL) {
        // Remove newline if it's read
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}

int main() {
    char textBuffer[256]; // Buffer to store user input

    // Get user input
    getUserInput(textBuffer, sizeof(textBuffer));
    
    // Convert and print Morse code
    textToMorse(textBuffer);

    return 0;
}