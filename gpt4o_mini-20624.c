//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LEN 100

// Morse Code representation for each alphabet and digit
const char* morseCode[] = {
    ".-",   "-...", "-.-.", "-..",  ".",    "..-.", "--.",  "....", "..",
    ".---", "-.-",  ".-..", "--",   "-.",   "---",  ".--.", "--.-", ".-.", 
    "...",  "-",    "..-",   "...-", ".--",  "-..-", "-.--", "--..", 
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----."
};

// Character to Morse code map
char charToMorse(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return morseCode[ch - 'A'];
    } else if (ch >= 'a' && ch <= 'z') {
        return morseCode[ch - 'a'];
    } else if (ch >= '0' && ch <= '9') {
        return morseCode[ch - '0' + 26]; // Offset for digits
    } 
    return " "; // For unsupported characters
}

// Function to convert text to Morse code
void textToMorse(const char *text, char *morse) {
    morse[0] = '\0'; // Initialize Morse code string
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            strcat(morse, " / "); // Separator for words
        } else {
            strcat(morse, charToMorse(text[i]));
            strcat(morse, " "); // Separator for characters
        }
    }
}

// Function to clean up input
void cleanInput(char *input) {
    size_t len = strlen(input);
    for (size_t i = 0; i < len; i++) {
        input[i] = toupper(input[i]); // Convert to uppercase
        if (!(isalpha(input[i]) || isdigit(input[i]) || input[i] == ' ')) {
            input[i] = ' '; // Replace unsupported chars with space
        }
    }
}

// Main function
int main() {
    char input[MAX_LEN];
    char morse[MAX_LEN * 5]; // Morse code max length (rough estimate)
    
    printf("Welcome to Text to Morse Code Converter!\n");
    printf("Please enter the text to convert (max %d characters):\n", MAX_LEN - 1);
    
    // Taking input from user
    if (fgets(input, MAX_LEN, stdin) != NULL) {
        cleanInput(input); // Clean up the input string
        textToMorse(input, morse); // Convert to Morse
        printf("Morse Code:\n%s\n", morse); // Output the Morse code
    } else {
        printf("Error reading input. Please try again.\n");
    }

    return 0;
}