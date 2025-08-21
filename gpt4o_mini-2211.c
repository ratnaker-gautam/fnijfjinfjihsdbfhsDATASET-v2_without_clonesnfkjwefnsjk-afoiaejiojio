//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>

// Define the Morse code representations for each letter and digit
const char *morseCode[] = {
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
    "----.", // 9
};

// Helper function to convert characters to Morse code
void textToMorse(char *text) {
    int i, j;
    int length = strlen(text);
    
    // Traverse each character in the input text
    for (i = 0; i < length; i++) {
        char c = text[i];
        
        // Handle spaces in the input
        if (c == ' ') {
            printf("   "); // Space between words
            continue;
        }
        
        // Convert uppercase to lowercase
        if (c >= 'A' && c <= 'Z') {
            c += 'a' - 'A';
        }

        // Check if the character is valid (A-Z or 0-9)
        if (c >= 'a' && c <= 'z') {
            printf("%s ", morseCode[c - 'a']);
        } else if (c >= '0' && c <= '9') {
            printf("%s ", morseCode[c - '0' + 26]);
        } 
    }
}

int main() {
    char inputText[256];

    // Display instructions to the user
    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter your text (letters and digits only):\n");
    
    // Getting the input text from the user
    fgets(inputText, 256, stdin);
    
    // Removing newline character if present
    inputText[strcspn(inputText, "\n")] = 0;

    // Calling the function to convert the entered text to Morse code
    printf("Morse Code:\n");
    textToMorse(inputText);
    printf("\n");

    return 0;
}