//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Morse code mappings for characters
const char *morseCode[] = {
    "A", ".-", "B", "-...", "C", "-.-.",
    "D", "-..", "E", ".",
    "F", "..-.", "G", "--.", "H", "....",
    "I", "..", "J", ".---", "K", "-.-", 
    "L", ".-..", "M", "--", "N", "-.",
    "O", "---", "P", ".--.", "Q", "--.-", 
    "R", ".-.", "S", "...", "T", "-",
    "U", "..-", "V", "...-", "W", ".--", 
    "X", "-..-", "Y", "-.--", "Z", "--..",
    "1", ".----", "2", "..---", "3", "...--", 
    "4", "....-", "5", ".....", "6", "-....",
    "7", "--...", "8", "---..", "9", "----.",
    "0", "-----", " ", "/"
};

// Function to convert character to its Morse code equivalent
const char *charToMorse(char c) {
    if (isalpha(c)) {
        return morseCode[(toupper(c) - 'A') * 2 + 1];
    }
    if (isdigit(c)) {
        return morseCode[(c - '0' + 26) * 2 + 1];
    }
    if (c == ' ') {
        return morseCode[26 * 2 + 1]; // space to morse
    }
    return "";
}

// Function to convert a string to Morse code
void stringToMorse(const char *input) {
    printf("Morse Code: ");
    for (int i = 0; i < strlen(input); i++) {
        const char *morse = charToMorse(input[i]);
        if (strlen(morse) > 0) {
            printf("%s ", morse);
        }
    }
    printf("\n");
}

// Function to read input from the user
void readInput(char *buffer, size_t size) {
    printf("Enter a message to convert to Morse code: ");
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline character
    }
}

// Function to convert user input to Morse code and display it
void convertMessageToMorse() {
    const size_t BUFFER_SIZE = 256;
    char input[BUFFER_SIZE];

    readInput(input, BUFFER_SIZE);
    stringToMorse(input);
}

int main() {
    printf("Welcome to the Morse Code Converter!\n");
    convertMessageToMorse();
    
    // Additional functionality to handle continuous input
    char another;
    do {
        printf("Do you want to convert another message? (y/n): ");
        another = getchar();
        getchar(); // Consume newline character

        if (another == 'y' || another == 'Y') {
            convertMessageToMorse();
        }

    } while (another == 'y' || another == 'Y');

    printf("Thank you for using the Morse Code Converter! Goodbye.\n");
    return 0;
}