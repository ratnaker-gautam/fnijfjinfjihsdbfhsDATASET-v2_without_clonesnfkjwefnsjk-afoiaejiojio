//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: careful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

// Morse code representation of the English alphabet and digits
char* morse[] = {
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
    "-----", // 0
    ".----", // 1
    "..---", // 2
    "...--", // 3
    "....-", // 4
    ".....", // 5
    "-....", // 6
    "--...", // 7
    "---..", // 8
    "----."  // 9
};

// Function to convert a character to Morse code
void charToMorse(char ch, FILE* output) {
    if (isalpha(ch)) {
        ch = toupper(ch); // Convert to uppercase for uniformity
        fprintf(output, "%s ", morse[ch - 'A']);
    } else if (isdigit(ch)) {
        fprintf(output, "%s ", morse[ch - '0' + 26]);
    } else if (ch == ' ') {
        fprintf(output, "/ "); // Space is represented by a slash
    } else {
        fprintf(output, "? "); // Unknown character
    }
}

// Function to read input and convert it to Morse code
void convertToMorse(char* input, FILE* output) {
    for (int i = 0; input[i] != '\0'; i++) {
        charToMorse(input[i], output);
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    printf("Welcome to the Text to Morse Code Converter\n");
    printf("Please enter your text (max %d characters): ", MAX_INPUT_LENGTH - 1);
    
    // Read user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character from input if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Open an output file to save Morse code
        FILE* output = fopen("morse_output.txt", "w");
        if (output == NULL) {
            fprintf(stderr, "Error opening file for writing\n");
            return 1;
        }

        fprintf(output, "Morse Code Conversion:\n");
        convertToMorse(input, output);
        fprintf(output, "\n");
        
        // Close the output file
        fclose(output);
        printf("Conversion complete! Check 'morse_output.txt' for the result.\n");
    } else {
        fprintf(stderr, "Error reading input\n");
        return 1;
    }

    return 0;
}