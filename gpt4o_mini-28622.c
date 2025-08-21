//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

#define MAX_MESSAGE_LENGTH 256

// A structure representing the characters and their Morse code
struct MorseCode {
    char character;
    const char* code;
};

// Morse code mapping for A-Z and 0-9
struct MorseCode morse_table[] = {
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, {'E', "."},
    {'F', "..-."}, {'G', "--."}, {'H', "...."}, {'I', ".."}, {'J', ".---"},
    {'K', "-..-"}, {'L', ".-.."}, {'M', "--"}, {'N', "-."}, {'O', "---"},
    {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
    {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"}, {'Y', "-.--"},
    {'Z', "--.."}, {'0', "-----"}, {'1', ".----"}, {'2', "..---"},
    {'3', "...--"}, {'4', "....-"}, {'5', "....."}, {'6', "-...."},
    {'7', "--..."}, {'8', "---.."}, {'9', "----."}, {' ', "/"}
};

// Function to convert a character to Morse Code
const char* charToMorse(char ch) {
    for(int i = 0; i < sizeof(morse_table) / sizeof(morse_table[0]); i++) {
        if(morse_table[i].character == ch) {
            return morse_table[i].code;
        }
    }
    return "?"; // Unknown character
}

// Function to convert a message to Morse Code
void textToMorse(const char* message, char* morse_message) {
    morse_message[0] = '\0'; // Initialize morse_message as an empty string

    for(int i = 0; message[i] != '\0'; i++) {
        const char* morse_char = charToMorse(message[i]);
        strcat(morse_message, morse_char);
        strcat(morse_message, " "); // Space between Morse characters
    }
}

// A love letter in Plain Text
void romeoJulietLetter() {
    printf("A letter from Romeo:\n");
    printf("Oh, Juliet, my stars, my heart's delight,\n");
    printf("In whispers soft, I long to call thy name.\n");
    printf("Through moonlight's grace, in shadows of the night,\n");
    printf("I send thee love, forever, without shame.\n");
}

// Function to display the Morse Code Message
void displayMorse(const char* morse_message) {
    printf("\nBehold the Morse Code of thy message:\n");
    printf("%s\n", morse_message);
}

// Main function where love blooms
int main() {
    char message[MAX_MESSAGE_LENGTH];
    char morse_message[MAX_MESSAGE_LENGTH * 5]; // Allocating extra space for Morse Code

    romeoJulietLetter();

    printf("\nWrite thy love message to Juliet:\n");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = 0; // Remove newline character from input

    textToMorse(message, morse_message);
    displayMorse(morse_message);

    return 0; // The end of this tragic tale
}