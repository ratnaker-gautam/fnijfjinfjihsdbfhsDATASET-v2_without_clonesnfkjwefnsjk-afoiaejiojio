//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_MESSAGE_LENGTH 256
#define DOT_DURATION 200000    // Microseconds for dot duration
#define DASH_DURATION 600000   // Microseconds for dash duration
#define SPACE_DURATION 800000   // Microseconds for letter spacing
#define WORD_SPACE_DURATION 1400000 // Microseconds for word separation

// Morse Code representation of the alphabet and digits
const char* morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", 
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", 
    "..-", "...-", ".--", "-..-", "-.--", "--..", 
    "-----", ".----", "..---", "---..", "----."
};

// Corresponding characters for each Morse code
const char characters[] = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

void convertToUpper(char* str) {
    for (int i = 0; str[i]; ++i) {
        str[i] = toupper(str[i]);
    }
}

void playTone(int duration) {
    usleep(duration);
}

void sendMorseCode(char* message) {
    for (int i = 0; message[i]; ++i) {
        if (message[i] == ' ') {
            // Word space
            usleep(WORD_SPACE_DURATION);
            continue;
        }

        // Find the morse code for the character
        char* pos = strchr(characters, message[i]);
        if (pos) {
            int index = pos - characters;
            for (int j = 0; morseCode[index][j]; ++j) {
                if (morseCode[index][j] == '.') {
                    playTone(DOT_DURATION);
                } else if (morseCode[index][j] == '-') {
                    playTone(DASH_DURATION);
                }
                usleep(SPACE_DURATION); // Space between parts of the same letter
            }
            usleep(WORD_SPACE_DURATION); // Space between letters
        }
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];

    // Cyberpunk system startup sequence
    printf("\nInitializing CyberMorse Interface...\n");
    usleep(1500000); // simulate loading time
    printf("Engaging...\n");
    usleep(500000);
    printf("Network status: ONLINE\n");
    usleep(500000);
    printf("Protocol: MORSE\n");
    usleep(500000);
    printf("Awaiting input...\n\n");

    // Get user input
    printf("Input your message (max %d characters): ", MAX_MESSAGE_LENGTH - 1);
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = 0; // Remove newline character

    convertToUpper(message);
    printf("\nConverting message to Morse Code...\n");
    sendMorseCode(message);
    printf("\nMessage sent in Morse Code!\n");

    // System shutdown sequence
    printf("Disconnecting...\n");
    usleep(500000);
    printf("Shutting down...\n");

    return 0;
}