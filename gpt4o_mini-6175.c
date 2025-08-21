//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_STRING_LEN 100

const char* morseCode[] = {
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
    "--.."   // Z
};

char characterToUpper(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - ('a' - 'A');
    }
    return c;
}

void initializeMorseDictionary() {
    // The Morse Code dictionary is already initialized statically.
}

void convertToMorse(char* input, char* output) {
    int i, j = 0;
    for (i = 0; input[i] != '\0'; i++) {
        char c = characterToUpper(input[i]);
        if (c >= 'A' && c <= 'Z') {
            // Find index based on character
            int index = c - 'A';
            // Add Morse code to the output
            strcpy(&output[j], morseCode[index]);
            j += strlen(morseCode[index]);
            output[j++] = ' '; // Space between letters
        } else if (c == ' ') {
            output[j++] = '/'; // Use '/' to represent space in Morse code
            output[j++] = ' '; // Extra space for clarity
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main(void) {
    // Declare the input and output strings.
    char input[MAX_STRING_LEN];
    char output[MAX_STRING_LEN * 6]; // Enough room for Morse code
    
    // Initialize the Morse dictionary (not strictly necessary here).
    initializeMorseDictionary();
    
    // Greet the noble users.
    printf("Hark! Enter thy message to be transmuted to the ancient art of Morse Code:\n");
    fgets(input, MAX_STRING_LEN, stdin);
    
    // Remove newline if it exists.
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Convert the noble input to wondrous Morse Code.
    convertToMorse(input, output);

    // Present to the user the glorious Morse Code transmission.
    printf("Thy message in Morse Code art as follows:\n%s\n", output);

    return 0;
}