//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define DOT '.'
#define DASH '-'
#define SPACE ' '
#define MAX_LEN 1000

// Morse code structure definition
typedef struct {
    char letter;
    const char* code;
} MorseCode;

// Morse code mappings
MorseCode morse[] = {
    {'A', ".-"},    {'B', "-..."},  {'C', "-.-."}, {'D', "-.."},   {'E', "."},
    {'F', "..-."},  {'G', "--."},    {'H', "...."}, {'I', ".."},    {'J', ".---"},
    {'K', "-.-"},   {'L', ".-.."},   {'M', "--"},   {'N', "-."},    {'O', "---"},
    {'P', ".--."},  {'Q', "--.-"},   {'R', ".-."},  {'S', "..."},   {'T', "-"},
    {'U', "..-"},   {'V', "...-"},   {'W', ".--"},  {'X', "-..-"},  {'Y', "-.--"},
    {'Z', "--.."},  {'1', ".----"},  {'2', "..---"}, {'3', "...--"}, {'4', "....-"},
    {'5', "....."}, {'6', "-...."},  {'7', "--..."}, {'8', "---.."}, {'9', "----."},
    {'0', "-----"}, {' ', " "},      {'?', "..--.."}, {'.', ".-.-.-"}, {',', "--..--"}
};

// Function declarations
void toMorse(char input[], char output[]);
void initializeOutput(char output[], int length);
void printMorse(const char* output);

int main() {
    char input[MAX_LEN];
    char output[MAX_LEN * 6];  // Allocate enough space to cover Morse code

    while (1) {
        printf("Enter text to convert to Morse code (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin); // Read user input
        input[strcspn(input, "\n")] = 0;     // Remove new line character

        if (strcasecmp(input, "exit") == 0) {
            printf("Exiting the Morse code converter. Goodbye!\n");
            break; // Exit loop
        }

        initializeOutput(output, sizeof(output));
        toMorse(input, output);
        printMorse(output);
    }

    return 0;
}

// Function that initializes the output Morse code array
void initializeOutput(char output[], int length) {
    for (int i = 0; i < length; i++) {
        output[i] = '\0'; // Clear the output array
    }
}

// Function to convert text to Morse code
void toMorse(char input[], char output[]) {
    int index = 0;

    for (int i = 0; i < strlen(input); i++) {
        char ch = toupper(input[i]); // Convert to upper case
        for (int j = 0; j < sizeof(morse) / sizeof(MorseCode); j++) {
            if (morse[j].letter == ch) {
                if (index > 0) {
                    output[index++] = SPACE; // Add space between characters
                }
                const char* morseCode = morse[j].code;
                for (int k = 0; k < strlen(morseCode); k++) {
                    output[index++] = morseCode[k]; // Add Morse code to output
                }
                break; // Exit the loop once matched
            }
        }
    }
}

// Function to print the Morse code
void printMorse(const char* output) {
    printf("Morse Code: ");
    for (int i = 0; output[i] != '\0'; i++) {
        if (output[i] == SPACE) {
            printf(" / "); // Represent space between words
        } else {
            printf("%c", output[i]); // Print Morse character
        }
    }
    printf("\n");
}