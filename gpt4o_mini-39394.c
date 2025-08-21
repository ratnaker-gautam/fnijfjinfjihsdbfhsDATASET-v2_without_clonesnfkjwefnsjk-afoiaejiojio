//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Morse code representation for each alphabet and digit
char* morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", 
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", 
    "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", 
    ".....", "-....", "--...", "---..", "----."  // 0-9
};

// Function to convert characters to Morse code
void textToMorse(const char *text, FILE *outputFile) {
    for(int i = 0; text[i] != '\0'; i++) {
        char ch = toupper(text[i]);

        // Check for letters A-Z
        if(ch >= 'A' && ch <= 'Z') {
            fprintf(outputFile, "%s ", morseCode[ch - 'A']);
        }
        // Check for digits 0-9
        else if(ch >= '0' && ch <= '9') {
            fprintf(outputFile, "%s ", morseCode[ch - '0' + 26]);
        }
        // Space between words
        else if(ch == ' ') {
            fprintf(outputFile, "/ ");  // Using '/' to represent space
        }
        // Ignore any other characters
    }
}

// Main function
int main() {
    // Exciting introduction message!
    printf("Welcome to the Amazing Text to Morse Code Converter!\n");
    printf("Let's transform your text into a series of beeps and boops.\n");
    printf("Type your message and watch the magic happen!\n");

    // Input buffer
    char inputText[256];

    // Get user input
    printf("Please enter your message (max 255 characters): ");
    fgets(inputText, sizeof(inputText), stdin);

    // Creating a file to write Morse code
    FILE *outputFile = fopen("morse_code.txt", "w");
    if (outputFile == NULL) {
        fprintf(stderr, "Error opening file for writing!\n");
        exit(EXIT_FAILURE);
    }

    // Converting text to Morse Code
    fprintf(outputFile, "Original Text: %s\n", inputText);
    fprintf(outputFile, "Morse Code: ");
    textToMorse(inputText, outputFile);
    
    // Final congratulatory message!
    printf("Conversion complete! Check morse_code.txt for your Morse code.\n");

    // Closing the file
    fclose(outputFile);
    
    // Ending statement
    printf("Thank you for using the Amazing Text to Morse Code Converter! 🎉\n");
    return 0;
}