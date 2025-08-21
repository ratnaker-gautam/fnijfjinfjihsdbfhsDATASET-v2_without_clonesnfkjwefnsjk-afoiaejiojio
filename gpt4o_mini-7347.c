//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Define Morse Code mappings for each character
const char *morse_code[] = {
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

// Function to get Morse code for a character
const char* get_morse(char c) {
    if (isalpha(c)) {
        return morse_code[toupper(c) - 'A'];
    } else if (isdigit(c)) {
        return morse_code[c - '0' + 26]; // Start after letters
    }
    return " "; // Space for unsupported characters
}

// Function to convert text to Morse code
void text_to_morse(const char *input, char *output) {
    char morse_buffer[6]; // To accommodate max morse length for a character
    output[0] = '\0'; // Initialize output
    for (int i = 0; input[i] != '\0'; i++) {
        const char *morse_char = get_morse(input[i]);
        strcat(output, morse_char);
        if (input[i] != ' ') {
            strcat(output, " "); // Separate Morse characters with space
        } else {
            strcat(output, "  "); // Extra space for word separation
        }
    }
}

// Function to read string input from the user
void read_input(char *buffer, size_t size) {
    printf("Enter text to convert to Morse code (max %zu characters): ", size - 1);
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove trailing newline
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH * 5]; // Output buffer (overestimate for morse)

    read_input(input, sizeof(input));
    text_to_morse(input, output);

    printf("Morse code: %s\n", output);
    return 0;
}