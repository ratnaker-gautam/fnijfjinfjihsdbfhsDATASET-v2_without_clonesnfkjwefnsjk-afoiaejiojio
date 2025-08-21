//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Morse code dictionary
const char *morseCode[] = {
    "A", ".-",     "B", "-...",   "C", "-.-.",   "D", "-..",
    "E", ".",      "F", "..-.",   "G", "--.",    "H", "....",
    "I", "..",     "J", ".---",   "K", "-.-",    "L", ".-..",
    "M", "--",     "N", "-.",     "O", "---",    "P", ".--.",
    "Q", "--.-",   "R", ".-.",    "S", "...",    "T", "-",
    "U", "..-",    "V", "...-",   "W", ".--",    "X", "-..-",
    "Y", "-.--",   "Z", "--..",

    "0", "-----",  "1", ".----",  "2", "..---",  "3", "...--",
    "4", "....-",  "5", ".....",  "6", "-....",  "7", "--...",
    "8", "---..",  "9", "----.",  " ", "/"
};

// Function to convert text to Morse code
void textToMorse(const char* text, char* morse) {
    morse[0] = '\0'; // Initialize the morse string
    for (int i = 0; text[i] != '\0'; i++) {
        char c = toupper(text[i]);
        for (int j = 0; j < 36; j++) {
            if (morseCode[j * 2][0] == c) {
                strcat(morse, morseCode[j * 2 + 1]);
                strcat(morse, " "); // Add space for separation
                break;
            }
        }
    }
}

// Function to simulate the ruins of a post-apocalyptic world
void displayApocalypticMessage() {
    printf("=====================================\n");
    printf("  WELCOME TO THE MORSE CODE RUINS   \n");
    printf("  HERE, YOUR WORDS MAY STILL RESONATE\n");
    printf("=====================================\n");
    printf("A brave soul like you can revive the echoes of the past.\n");
    printf("Input your message and let it drift through the wastelands...\n");
    printf("=====================================\n");
}

// Main function – the last bastion of hope
int main() {
    displayApocalypticMessage();

    char text[256]; // Buffer for user input
    char morse[1024]; // Buffer for Morse code output

    printf("Enter your message (up to 255 characters): ");
    fgets(text, sizeof(text), stdin); // Reading input from user
    text[strcspn(text, "\n")] = 0; // Remove newline character if present

    textToMorse(text, morse); // Convert text to Morse code
    printf("Morse Code: %s\n", morse); // Output the result

    printf("=====================================\n");
    printf("     Let the world hear your voice!  \n");
    printf("     Press any key to leave the ruins.\n");
    getchar(); // Wait for user to acknowledge the end
    return 0; // Exit the program
}