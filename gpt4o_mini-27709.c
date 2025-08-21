//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

// Morse code representation for A-Z, 0-9, and space
const char *morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", // 0-4
    ".....", "-....", "--...", "---..", "----." // 5-9
};

void textToMorse(char *text, int len) {
    // Base case: if the length is zero, return
    if (len <= 0) {
        return;
    }

    // Process the first character
    char currentChar = toupper(text[0]);
    
    if (currentChar >= 'A' && currentChar <= 'Z') {
        // Print corresponding Morse code for A-Z
        printf("%s ", morseCode[currentChar - 'A']);
    } else if (currentChar >= '0' && currentChar <= '9') {
        // Print corresponding Morse code for 0-9
        printf("%s ", morseCode[currentChar - '0' + 26]);
    } else if (currentChar == ' ') {
        // Print a space for spaces
        printf("/ "); // Morse code uses '/' to represent space between words
    }

    // Recursive call with the rest of the string
    textToMorse(text + 1, len - 1);
}

int main() {
    char input[MAX];
    
    // Get input from user
    printf("Enter a string to convert to Morse code (max %d characters): ", MAX - 1);
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character
    input[strcspn(input, "\n")] = 0; 
    
    // Get the length of the input
    int length = strlen(input);

    printf("Morse Code: ");
    textToMorse(input, length); // Call recursive function
    printf("\n");
    
    return 0;
}