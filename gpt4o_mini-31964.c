//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 1024

// Morse Code representations for each alphanumeric character
const char* morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", 
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", 
    "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----.", // 0-9
    // Space and other characters can be omitted or customized
};

char getMorseCode(char ch) {
    if (isalpha(ch)) {
        return morseCode[toupper(ch) - 'A'];
    } else if (isdigit(ch)) {
        return morseCode[ch - '0' + 26]; // Offset for digits
    }
    return NULL; // Return NULL for unsupported characters
}

void printMorseCode(const char* text) {
    printf("Converted Morse Code:\n");
    for (int i = 0; text[i] != '\0'; i++) {
        char ch = text[i];
        if (ch == ' ') {
            printf("  "); // Space in Morse code
        } else {
            const char* morse = getMorseCode(ch);
            if (morse) {
                printf("%s ", morse);
            } else {
                printf("? ");
            }
        }
    }
    printf("\n");
}

int main() {
    char input[MAX_INPUT];
    
    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter the text you want to convert (max %d characters):\n", MAX_INPUT - 1);
    
    // Read user input
    if (fgets(input, MAX_INPUT, stdin) != NULL) {
        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        // Display Morse code conversion
        printMorseCode(input);
    } else {
        printf("Error reading input.\n");
    }
    
    return 0;
}