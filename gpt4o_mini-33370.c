//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: medieval
#include <stdio.h>
#include <string.h>

// A scroll of Morse code representations for each character of the alphabet and numbers
char *morse_code[] = {
    ".-",    // A
    "-...",  // B
    "-.-.",  // C
    "-..",   // D
    "." ,    // E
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

// A function to map characters to their Morse code representations.
void char_to_morse(char c) {
    if (c >= 'A' && c <= 'Z') {
        printf("%s ", morse_code[c - 'A']);
    } else if (c >= '0' && c <= '9') {
        printf("%s ", morse_code[c - '0' + 26]);
    } else if (c == ' ') {
        printf("/ "); // Space represents a pause in Morse
    } else {
        printf("?? "); // Unknown character
    }
}

// The scroll of wisdom for the conversion process
void conversion_scroll() {
    printf("Hear ye, hear ye! This program doth convert letters and numbers into Morse code,\n");
    printf("forsooth! Speak, and the code shall be born as stars twinkling in the night!\n\n");
}

// The royal court of the main function that begins the tale
int main() {
    char message[256];

    conversion_scroll();

    printf("Speak thy message, noble soul: ");
    fgets(message, sizeof(message), stdin); // Capture the message from the user

    // Convert the message to uppercase to match the Morse mapping
    for (int i = 0; message[i]; i++) {
        message[i] = toupper(message[i]);
    }

    printf("\nHere cometh thy message in Morse code:\n");

    // Journeying through each character in the message
    for (int j = 0; j < strlen(message); j++) {
        char_to_morse(message[j]);
    }

    printf("\nGo forth and spread thy Morse code across the realm!\n");

    return 0; // Ends the tale with tranquility
}