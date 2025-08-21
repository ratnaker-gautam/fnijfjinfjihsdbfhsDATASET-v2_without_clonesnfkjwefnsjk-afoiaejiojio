//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Morse Code representation
#define CODE_LENGTH 36

// Represent Morse code for letters A-Z and digits 0-9
const char* morse_code[CODE_LENGTH] = {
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

// Function to convert text to Morse code
void text_to_morse(const char* text) {
    int i, j;
    for (i = 0; text[i] != '\0'; i++) {
        char character = toupper(text[i]);
        
        if (character >= 'A' && character <= 'Z') {
            // Convert letter A-Z to Morse code
            printf("%s ", morse_code[character - 'A']);
        } else if (character >= '0' && character <= '9') {
            // Convert digit 0-9 to Morse code
            printf("%s ", morse_code[26 + character - '0']);
        } else if (character == ' ') {
            // Add space for word separation
            printf("/ ");
        } else {
            // For any other character, just print a question mark
            printf("? ");
        }
    }
    printf("\n");
}

// Function to print introduction
void print_intro() {
    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Enter text to convert into Morse code, or type 'exit' to quit.\n");
}

// Function to handle input and conversion
void handle_conversion() {
    char input[256];
    
    while (1) {
        printf(">> ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Perform conversion
        printf("Morse Code: ");
        text_to_morse(input);
    }
}

int main() {
    print_intro();
    handle_conversion();
    return 0;
}