//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Morse code mapping for each alphabet and number
const char* morseCodeMap[36] = {
    ".-",    // A
    "-...",  // B
    "-.-.",  // C
    "-..",   // D
    ".",     // E
    "..-.",  // F
    "--.",   // G
    "....",  // H
    "..",    // I
    ".---",  // J
    "-.-",   // K
    ".-..",  // L
    "--",    // M
    "-.",    // N
    "---",   // O
    ".--.",  // P
    "--.-",  // Q
    ".-.",   // R
    "...",   // S
    "-",     // T
    "..-",   // U
    "...-",  // V
    ".--",   // W
    "-..-",  // X
    "-.--",  // Y
    "--..",  // Z
    "0",     // 0
    ".----",  // 1
    "..---",  // 2
    "...--",  // 3
    "....-",  // 4
    ".....",  // 5
    "-....",  // 6
    "--...",  // 7
    "---..",  // 8
    "----.",  // 9
};

// Function declarations
void convertToMorse(const char* input);
void printMorseCode(char character);
void displayInstructions();

int main() {
    char input[256];

    displayInstructions();
  
    // Loop to keep the program running until the user decides to quit
    while (1) {
        printf("Type your message (Type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character
        
        if (strcasecmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }
  
        printf("Converting the message to Morse code...\n");
        convertToMorse(input);
        printf("\n");
    }

    return 0;
}

void displayInstructions() {
    printf("Welcome to the Morse Code Converter!\n");
    printf("Enter any message to convert it to Morse code.\n");
    printf("You can use letters A-Z and numbers 0-9.\n");
    printf("Type 'exit' whenever you want to leave the program.\n");
}

void convertToMorse(const char* input) {
    printf("Your input in Morse code is: ");
    for (int i = 0; input[i] != '\0'; i++) {
        char currentChar = toupper(input[i]);
        if (currentChar >= 'A' && currentChar <= 'Z') {
            printMorseCode(currentChar);
        } else if (currentChar >= '0' && currentChar <= '9') {
            printMorseCode(currentChar);
        } else if (currentChar == ' ') {
            printf("   ");  // Space between words in Morse code
        }
    }
    printf("\n");
}

void printMorseCode(char character) {
    int index;

    if (character >= 'A' && character <= 'Z') {
        index = character - 'A';
    } else if (character >= '0' && character <= '9') {
        index = character - '0' + 26; // Numbers are mapped after letters
    } else {
        return; // Invalid character, do nothing
    }

    printf("%s ", morseCodeMap[index]);
}