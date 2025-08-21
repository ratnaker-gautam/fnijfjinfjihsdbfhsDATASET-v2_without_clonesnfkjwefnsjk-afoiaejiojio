//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

// Morse code mapping
const char *morse[] = {
    ".-",    "-...",  "-.-.", "-..",   ".",     "..-.", 
    "--.",   "....",  "..",   ".---",  "-.-",   ".-..", 
    "--",    "-.",    "---",   ".--.",  "--.-",  ".-.",   
    "...",   "-",     "..-",   "...-",  ".--",   "-..-",  
    "-.--",  "--..",  " "   // Space for better visual separation
};

// Function to get the Morse code for the given character
const char* getMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morse[c - 'A'];
    } else if (c >= 'a' && c <= 'z') {
        return morse[c - 'a'];
    } else if (c == ' ') {
        return morse[26];
    } 
    return ""; // Non-alphabetic characters return an empty string
}

// Function to convert input string to Morse code
void convertToMorse(const char *input) {
    char output[MAX_SIZE] = "";
    
    for (size_t i = 0; i < strlen(input); i++) {
        const char* code = getMorse(input[i]);
        if (strlen(code) > 0) {
            strcat(output, code);
            strcat(output, " "); // Add a space between Morse characters
        }
    }
    
    printf("Morse Code: %s\n", output);
}

// Shocked display function
void shockedDisplay(const char *input) {
    printf("📡🚨 SHOCKING MORSE CODE CONVERTER 🚨📡\n");
    printf("-------------------------------------\n");
    printf("🧐 INPUT TEXT: \"%s\"\n", input);
    printf("➡️  LET'S CONVERT TO MORSE CODE:\n");
    
    convertToMorse(input);
    
    printf("💡 [SURPRISE!]\n");
    printf("📡 END OF CONVERSION 📡\n");
}

int main() {
    char input[MAX_SIZE];

    printf("👾 Enter your text (max %d characters): ", MAX_SIZE - 1);
    fgets(input, MAX_SIZE, stdin);
    
    // Remove the newline character if present
    strtok(input, "\n");
    
    shockedDisplay(input);
    
    return 0;
}