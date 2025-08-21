//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 100

// Morse code representation for each letter and number
const char *morseCodes[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----." // 0-9
};

// Corresponding character to Morse index
char characters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

// Function to convert a single character to Morse code
void charToMorse(char c) {
    c = toupper(c); // Convert to uppercase
    for (int i = 0; i < strlen(characters); i++) {
        if (c == characters[i]) {
            printf("%s ", morseCodes[i]);
            return;
        }
    }
    printf("/ "); // Separator for unsupported characters
}

// Main function
int main() {
    char input[MAX_INPUT];

    printf("Welcome to the joyful Text to Morse Code Converter! 🎉\n");
    printf("Type in your text (max %d characters):\n", MAX_INPUT - 1);
    
    // Read input from the user
    fgets(input, MAX_INPUT, stdin);
    // Remove newline character from the input if present
    input[strcspn(input, "\n")] = 0;

    printf("Your Text: %s\n", input);
    printf("Morse Code: ");

    // Loop through each character in the input string and convert to Morse code
    for (int i = 0; i < strlen(input); i++) {
        charToMorse(input[i]);
    }

    printf("\nHappy Morse Coding! ✨\n");
    return 0;
}