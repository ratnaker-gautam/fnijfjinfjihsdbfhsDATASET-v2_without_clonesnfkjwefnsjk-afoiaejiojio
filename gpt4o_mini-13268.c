//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Morse code representation for each letter and numeral
const char* morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----."  // 0-9
};

// Corresponding characters for Morse code
const char characters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

void printUsage() {
    printf("========================================\n");
    printf("  Welcome to the Cheerful Morse Code  \n");
    printf("          Converter Program!           \n");
    printf("========================================\n");
    printf("Usage: Enter text and hit Enter to see \n");
    printf("it converted into Morse code!\n");
    printf("========================================\n");
}

void convertToMorse(const char* input) {
    printf("Your text in Morse code:\n");

    for (int i = 0; i < strlen(input); i++) {
        char c = toupper(input[i]);
        if (c == ' ') {
            printf("   "); // Represent space between words
        } else {
            const char *morseChar = NULL;

            // Check if the character is in our array
            for (int j = 0; j < 36; j++) {
                if (characters[j] == c) {
                    morseChar = morseCode[j];
                    break;
                }
            }

            if (morseChar) {
                printf("%s ", morseChar);
            } else {
                printf("[?] "); // Unknown character
            }
        }
    }
    printf("\n");
}

int main() {
    printUsage();
    
    char input[256]; // Buffer to hold user input
    printf("\nEnter your text: ");
    
    // Read user's input
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    // Convert the input to Morse code
    convertToMorse(input);
    
    printf("========================================\n");
    printf("      Thank you for using our program! \n");
    printf("        Have a cheerful day! :)        \n");
    printf("========================================\n");

    return 0;
}