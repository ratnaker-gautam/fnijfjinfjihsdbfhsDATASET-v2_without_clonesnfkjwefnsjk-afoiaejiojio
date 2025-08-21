//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

// Define Morse code for A-Z and 0-9
const char *morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", 
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", 
    "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----." // 0-9
};

// Function prototypes
void toUpperCase(char *str);
void convertToMorse(char *input, char *output);
void printMorseCode(char *morse);

int main() {
    char input[MAX_LEN];
    char morseOutput[MAX_LEN * 5];  // More than enough space to accommodate Morse code
    
    printf("Enter a string to convert to Morse Code: ");
    fgets(input, MAX_LEN, stdin);

    // Remove newline character from input if present
    input[strcspn(input, "\n")] = 0;

    // Convert the input string to uppercase
    toUpperCase(input);

    // Convert the input text to Morse code
    convertToMorse(input, morseOutput);

    // Print Morse code
    printMorseCode(morseOutput);

    return 0;
}

// Function to convert string to uppercase
void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

// Function to convert the input text to Morse code
void convertToMorse(char *input, char *output) {
    output[0] = '\0';  // Initialize output string
    
    for (int i = 0; input[i]; i++) {
        if (input[i] >= 'A' && input[i] <= 'Z') {
            // Convert letters A-Z to Morse
            strcat(output, morseCode[input[i] - 'A']);
            strcat(output, " ");  // Add space between Morse letters
        } else if (input[i] >= '0' && input[i] <= '9') {
            // Convert digits 0-9 to Morse
            strcat(output, morseCode[input[i] - '0' + 26]);
            strcat(output, " ");  // Add space between Morse letters
        } else if (input[i] == ' ') {
            // Add separator for spaces
            strcat(output, "/ ");  // Use "/" to represent space in Morse
        }
    }
}

// Function to print the Morse code
void printMorseCode(char *morse) {
    printf("Morse Code:\n%s\n", morse);
}