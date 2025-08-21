//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Morse Code Representation for each alphabet and number
const char *morse_code_map[36] = {
    ".-",   // A
    "-...", // B
    "-.-.", // C
    "-..",  // D
    ".",    // E
    "..-.", // F
    "--.",  // G
    "....", // H
    "..",   // I
    ".---", // J
    "-.-",  // K
    ".-..", // L
    "--",   // M
    "-.",   // N
    "---",  // O
    ".--.", // P
    "--.-", // Q
    ".-.",  // R
    "...",  // S
    "-",    // T
    "..-",  // U
    "...-", // V
    ".--",  // W
    "-..-", // X
    "-.--", // Y
    "--..", // Z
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

// Function to convert character to Morse code
void char_to_morse(char ch, char *output) {
    if (ch >= 'A' && ch <= 'Z') {
        strcpy(output, morse_code_map[ch - 'A']);
    } else if (ch >= '0' && ch <= '9') {
        strcpy(output, morse_code_map[26 + (ch - '0')]);
    } else {
        // For unsupported characters, output nothing
        output[0] = '\0';
    }
}

// Function to convert a string to Morse code
void string_to_morse(const char *input, char *output) {
    char morse_char[8]; // Max Morse code length including space
    output[0] = '\0'; // Initialize output string to be empty

    for (size_t i = 0; i < strlen(input); i++) {
        char ch = toupper(input[i]);
        char_to_morse(ch, morse_char);

        if (morse_char[0] != '\0') {
            strcat(output, morse_char);
            strcat(output, " "); // Add a space between Morse characters
        } else if (ch == ' ') {
            strcat(output, "/ "); // Use '/' for space between words
        }
    }
}

// Main function
int main() {
    char input[256];
    char output[1024];

    printf("Welcome to the Magical Morse Code Converter!\n");
    printf("Enter your text (type 'exit' to quit): \n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from the input string
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Magical Morse Code Converter. Farewell!\n");
            break;
        }

        // Convert to Morse Code
        string_to_morse(input, output);
        
        // Display the result
        printf("Morse Code: %s\n", output);
    }

    return 0;
}