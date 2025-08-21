//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256

// Morse code mappings for letters and digits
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

const char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

// Function to convert text to Morse code
void text_to_morse(const char *text) {
    int i, j;
    char output[MAX_LEN * 6];  // Assuming max 6 symbols per character
    output[0] = '\0';           // Initialize output string

    for (i = 0; text[i] != '\0'; i++) {
        char ch = text[i];
        if (ch >= 'A' && ch <= 'Z') {
            strcat(output, morse_code[ch - 'A']);
        } else if (ch >= '0' && ch <= '9') {
            strcat(output, morse_code[26 + ch - '0']);
        } else if (ch == ' ') {
            strcat(output, "/");  // Use '/' for space
        }
        strcat(output, " ");  // Separate Morse codes with space
    }

    printf("Encoded Morse Code: %s\n", output);
}

// Function to get input from survivors
void get_input(char *buffer, size_t size) {
    printf("Please, tell us your message (survivors code): ");
    
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove the trailing newline character
}

int main() {
    char message[MAX_LEN];

    printf("==== Welcome to the Morse Code Transmitter ====\n");
    printf("In this desolated world, few means of communication remain...\n");
    printf("This machine will transcribe your words into Morse Code\n");
    printf("Let the echoes of our voices carry across the wasteland.\n\n");

    get_input(message, sizeof(message));

    // Convert the input message to Morse code
    text_to_morse(message);

    printf("May your signals be heard far and wide, brave survivor.\n");
    return 0;
}