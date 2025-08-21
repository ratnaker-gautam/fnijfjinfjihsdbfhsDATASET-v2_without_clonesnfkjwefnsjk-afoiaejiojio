//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a structure to map each character to its Morse code
typedef struct {
    char letter;
    char *morse;
} MorseCodeMapping;

// Function prototypes
void initMorseCode(MorseCodeMapping *morseCodes);
void convertToMorse(const char *input, MorseCodeMapping *morseCodes);
void printMorseCode(const char *morseStr);

// Main function
int main() {
    // Define an array to hold Morse code mappings
    MorseCodeMapping morseCodes[36];
    initMorseCode(morseCodes);

    // User input
    char input[256];
    printf("Enter the text to convert to Morse code (Max 255 characters): ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character from input if present
    input[strcspn(input, "\n")] = '\0';

    // Convert the input text to Morse code
    convertToMorse(input, morseCodes);

    return 0;
}

// Initialize the Morse code mappings
void initMorseCode(MorseCodeMapping *morseCodes) {
    // Mapping for A-Z and 0-9 letters
    const char *morseAlphabet[] = {
        ".-",   "-...", "-.-.", "-..",  ".",    "..-.", "--.",  "....", 
        "..",   ".---", "-.-",  ".-..", "--",   "-.",   "---",   ".--.", 
        "--.-", ".-.",  "...",  "-",    "..-",  "...-",  ".--",   "-..-", 
        "-.--", "--..", "-----", ".----", "..---", "...--", "....-", ".....", 
        "-....", "--...", "---..", "----."
    };
    
    for (int i = 0; i < 26; ++i) {
        morseCodes[i].letter = 'A' + i;
        morseCodes[i].morse = (char *)morseAlphabet[i];
    }
    
    for (int i = 0; i < 10; ++i) {
        morseCodes[26 + i].letter = '0' + i;
        morseCodes[26 + i].morse = (char *)morseAlphabet[26 + i];
    }
}

// Convert input text to Morse code
void convertToMorse(const char *input, MorseCodeMapping *morseCodes) {
    char morseStr[512] = ""; // Store the resulting Morse code

    for (size_t i = 0; i < strlen(input); ++i) {
        char c = toupper(input[i]);
        // Skip spaces
        if (c == ' ') {
            strcat(morseStr, "   "); // Three spaces for separation of words
            continue;
        }
        
        int found = 0; // Flag to check if the letter was found
        for (int j = 0; j < 36; ++j) {
            if (morseCodes[j].letter == c) {
                strcat(morseStr, morseCodes[j].morse);
                strcat(morseStr, " "); // Space between letters
                found = 1;
                break;
            }
        }
        if (!found) {
            fprintf(stderr, "Warning: The character '%c' is not supported in Morse code.\n", c);
        }
    }

    // Print the final Morse code
    printMorseCode(morseStr);
}

// Function to print the Morse code
void printMorseCode(const char *morseStr) {
    printf("Morse Code:\n%s\n", morseStr);
}