//Falcon2-11B DATASET v1.0 Category: Text to Morse code conversion ; Style: thoughtful
#include <stdio.h>
#include <ctype.h>

// Define a function to convert text to Morse code
void textToMorse(char* text) {
    int len = strlen(text);
    int i = 0;
    
    // Iterate over the characters in the text
    while (i < len) {
        // Convert the character to upper case
        char c = toupper(text[i]);
        
        // Check if the character is a letter
        if (isalpha(c)) {
            // Convert the letter to Morse code
            int morseCode = 0;
            if (isupper(c)) {
                morseCode = (c - 'A' + 1) * 2;
            } else {
                morseCode = (c - 'a' + 1) * 2;
            }
            
            // Print the Morse code
            printf("%c", morseCode);
            
            // Move to the next character
            i++;
        } else {
            // If the character is not a letter, print a space
            printf(" ");
            
            // Move to the next character
            i++;
        }
    }
    
    // Print a new line
    printf("\n");
}

int main() {
    // Prompt the user for input
    printf("Enter some text: ");
    char text[100];
    fgets(text, sizeof(text), stdin);
    
    // Convert the text to Morse code
    textToMorse(text);
    
    // Print a new line
    printf("\n");
    
    return 0;
}