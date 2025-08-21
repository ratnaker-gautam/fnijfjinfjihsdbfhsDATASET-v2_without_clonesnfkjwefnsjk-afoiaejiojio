//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_CODE_LENGTH 1000

// Morse code dictionary for A-Z and 0-9
const char *morseCode[] = {
    ".-",   "-...", "-.-.", "-..",  ".",    "..-.", "--.",  "....", "..",   ".---", 
    "-.-",  ".-..", "--",   "-.",   "---",  ".--.", "--.-", ".-.",  "...",  "-",   
    "..-",   "...-", ".--",  "-..-", "-.--", "--..", 
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----."
};

// Map letters and digits to indices
int charToIndex(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c - 'A';  // For A-Z
    } else if (c >= '0' && c <= '9') {
        return c - '0' + 26; // For 0-9
    }
    return -1; // Not a valid character
}

// Recursive function to convert text to Morse code
void textToMorse(const char *text, char *morseOutput, int index) {
    if (text[index] == '\0') { // Base case: end of the string
        return;
    }
    
    // Ignore non-alphanumeric characters
    if (text[index] == ' ') {
        strcat(morseOutput, " / "); // Space indicates a word separator in Morse code
    } else {
        char c = toupper(text[index]);
        int morseIndex = charToIndex(c);
        
        if (morseIndex != -1) {
            strcat(morseOutput, morseCode[morseIndex]);
            strcat(morseOutput, " "); // Space between Morse code letters
        }
    }
    
    // Recursive call for the next character
    textToMorse(text, morseOutput, index + 1);
}

int main() {
    char text[256];
    char morseOutput[MAX_CODE_LENGTH] = "";

    printf("Enter text to convert to Morse code: ");
    fgets(text, sizeof(text), stdin);

    // Remove newline character if present
    text[strcspn(text, "\n")] = 0;

    // Convert text to Morse code
    textToMorse(text, morseOutput, 0);
    
    // Print the Morse code
    printf("Morse Code:\n%s\n", morseOutput);
    
    return 0;
}