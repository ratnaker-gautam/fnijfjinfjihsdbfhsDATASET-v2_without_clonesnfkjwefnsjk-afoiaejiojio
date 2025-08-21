//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Morse code representation for each letter and digit
char *morseCode[] = {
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

// Function to get Morse code for a given character
const char* getMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morseCode[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morseCode[26 + (c - '0')];
    }
    return ""; // Return empty string if character is not mapped
}

// Function to convert text to Morse code
void textToMorse(const char *text) {
    printf("Your Morse Code:\n");
    for (int i = 0; i < strlen(text); i++) {
        char c = toupper(text[i]); // Convert to uppercase
        const char *morse = getMorse(c);
        
        if (strlen(morse) > 0) {
            printf("%s ", morse);
        } else if (c == ' ') {
            printf("   "); // Space between words
        }
    }
    printf("\n");
}

// Main function to handle user interaction
int main() {
    char text[256];
    
    printf("Welcome to the Grateful Text-to-Morse Code Converter!\n");
    printf("I am so grateful for your interest in this program.\n");
    printf("Please enter the text you wish to convert to Morse code:\n");
    
    // Taking input from user
    fgets(text, sizeof(text), stdin);
    
    // Remove newline character if present
    text[strcspn(text, "\n")] = 0;
    
    printf("You entered: %s\n", text);
    textToMorse(text);
    
    printf("Thank you for using this program! Have a wonderful day!\n");
    
    return 0;
}