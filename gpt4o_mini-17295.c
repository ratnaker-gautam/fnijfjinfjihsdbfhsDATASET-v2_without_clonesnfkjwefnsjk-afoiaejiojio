//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX 1000

// Morse Code Dictionary
const char *morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", 
    ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", 
    "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."
};

// Function to convert characters to Morse Code
void charToMorse(char c, char *output) {
    if (c >= 'A' && c <= 'Z') {
        strcat(output, morseCode[c - 'A']);
        strcat(output, " "); // space between Morse codes
    } else if (c >= 'a' && c <= 'z') {
        strcat(output, morseCode[c - 'a']);
        strcat(output, " ");
    } else if (c == ' ') {
        strcat(output, "/ "); // space indication in Morse
    }
}

// Function to convert Text to Morse Code
void textToMorse(const char *text, char *morseOutput) {
    for (int i = 0; text[i] != '\0'; i++) {
        charToMorse(text[i], morseOutput);
    }
}

// Function to print a Cyberpunk aesthetic
void printCyberStyle() {
    printf("========================================\n");
    printf("  ENCRYPTED MORSE CODE TERMINAL v1.0\n");
    printf("========================================\n");
    printf(">>> Welcome to the Cyber Matrix Interface <<<\n\n");
}

int main() {
    char text[MAX];
    char morseOutput[MAX] = "";
    
    printCyberStyle();
    
    printf("Enter the message to encrypt into Morse Code:\n> ");
    fgets(text, MAX, stdin);
    
    // Remove trailing newline character
    text[strcspn(text, "\n")] = 0;
    
    // Convert text to Morse Code
    textToMorse(text, morseOutput);
    
    // Display the encrypted message in Morse Code
    printf("\n========================================\n");
    printf("        ENCRYPTED MORSE CODE:\n");
    printf("========================================\n");
    printf("%s\n", morseOutput);
    
    // Simulate a visual effect
    printf("\n======= Initiating transmission... =======\n");
    for (int i = 0; i < 5; i++) {
        printf("▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓\r");
        fflush(stdout);
        usleep(500000); // Sleep for half a second
        printf("                                    \r");
        fflush(stdout);
        usleep(500000); // Sleep for half a second
    }
    
    printf("\n======= Transmission Complete! =======\n");
    printf("========================================\n");
    
    return 0;
}