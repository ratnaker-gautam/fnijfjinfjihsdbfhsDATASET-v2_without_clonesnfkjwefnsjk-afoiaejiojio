//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: invasive
#include <stdio.h>
#include <string.h>

#define MAX_INPUT 256
#define DOT_DURATION 100 // duration for dot (ms)
#define DASH_DURATION 300 // duration for dash (ms)
#define SPACE_DURATION 700 // duration for space (ms)

// Morse code representations
const char* morseCodeMap[36] = {
    ".-",   "-...", "-.-.", "-..",  ".",    "..-.", "--.",  "....", // A - H
    "..",   ".---", "-.-",  ".-..", "--",   "-.",   "---",  ".--.", // I - P
    "--.-", ".-.",  "...",  "-",    "..-",   "...-",  ".--",  "-..-", // Q - X
    "-.--", "--.."                                               // Y - Z
};

const char* numMorseCodeMap[10] = {
    "-----", ".----", "..---", "...--", "....-", 
    ".....", "-....", "--...", "---..", "----."
};

// Function prototypes
void convertToMorse(const char* input);
void printMorse(const char* morseCode);
void delay(int milliseconds);

int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Morse Code Converter!\n");
    printf("Enter the text to convert (letters and numbers only): ");
    fgets(input, sizeof(input), stdin);
    
    // Strip newline character from the input
    input[strcspn(input, "\n")] = 0;

    // Convert the input to Morse code
    convertToMorse(input);

    return 0;
}

void convertToMorse(const char* input) {
    printf("Morse code representation:\n");
    for (int i = 0; i < strlen(input); i++) {
        char currentChar = input[i];
        
        if (currentChar >= 'A' && currentChar <= 'Z') {
            // Uppercase letters
            printMorse(morseCodeMap[currentChar - 'A']);
        } else if (currentChar >= 'a' && currentChar <= 'z') {
            // Lowercase letters
            printMorse(morseCodeMap[currentChar - 'a']);
        } else if (currentChar >= '0' && currentChar <= '9') {
            // Numbers
            printMorse(numMorseCodeMap[currentChar - '0']);
        } else if (currentChar == ' ') {
            // Space character
            delay(SPACE_DURATION);
            printf(" / "); // Indicate space in output
        } else {
            printf("Invalid character: %c\n", currentChar);
        }
    }

    printf("\n");
}

void printMorse(const char* morseCode) {
    for (int j = 0; j < strlen(morseCode); j++) {
        if (morseCode[j] == '.') {
            printf(".");
            delay(DOT_DURATION);
        } else if (morseCode[j] == '-') {
            printf("-");
            delay(DASH_DURATION);
        }
        // After each Morse character, we add a short space
        delay(DOT_DURATION);
    }
    // Pause between characters
    delay(SPACE_DURATION);
}

void delay(int milliseconds) {
    usleep(milliseconds * 1000);
}