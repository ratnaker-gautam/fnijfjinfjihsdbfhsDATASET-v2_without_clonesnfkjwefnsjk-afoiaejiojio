//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: artistic
#include <stdio.h>
#include <string.h>

// Morse Code representation for each alphabet and numeral
const char *morse[] = {
    ".-",   // A
    "-...", // B
    "-.-.", // C
    "-..",  // D
    ".",    // E
    "..-.", // F
    "--.",  // G
    "....", // H
    "..",   // I
    ".---", // J
    "-.-",  // K
    ".-..", // L
    "--",   // M
    "-.",   // N
    "---",  // O
    ".--.", // P
    "--.-", // Q
    ".-.",  // R
    "...",  // S
    "-",    // T
    "..-",  // U
    "...-", // V
    ".--",  // W
    "-..-", // X
    "-.--", // Y
    "--..", // Z
    "-----", // 0
    ".----", // 1
    "..---", // 2
    "...--", // 3
    "....-", // 4
    ".....", // 5
    "-....", // 6
    "--...", // 7
    "---..", // 8
    "----."  // 9
};

// Function to convert character to Morse code
void textToMorse(char *text) {
    int len = strlen(text);
    printf("Morse Code Output:\n");

    for (int i = 0; i < len; ++i) {
        char c = text[i];

        // Converting characters to uppercase to match Morse array index
        if ('a' <= c && c <= 'z') {
            c -= 'a' - 'A'; // Convert lowercase to uppercase
        }

        // Check if character is A-Z or 0-9
        if (c >= 'A' && c <= 'Z') {
            printf("%s ", morse[c - 'A']); // Print Morse code for letters
        } else if (c >= '0' && c <= '9') {
            printf("%s ", morse[c - '0' + 26]); // Print Morse code for numbers
        } else if (c == ' ') {
            printf("/ "); // Space in Morse code
        } else {
            printf("? "); // Unknown character
        }
    }
    printf("\n");
}

// The main artistic canvas of the program
int main() {
    // Canvas design in the form of ASCII art
    printf("===================================\n");
    printf("          TEXT TO MORSE CODE       \n");
    printf("         Artistic Converter        \n");
    printf("===================================\n");
    
    char input[100];
    printf("Enter your text (max 100 characters): ");
    fgets(input, sizeof(input), stdin);

    // Remove trailing newline character
    input[strcspn(input, "\n")] = 0;

    // Convert entered text to Morse code
    textToMorse(input);

    // Thanking the user for the input
    printf("Thank you for using our Morse Code Converter!\n");
    printf("===================================\n");
    return 0;
}