//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Classic Morse code table
char *morse_table[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", ".----", "..---", "...--",
    "....-", ".....", "-....", "--...", "---..", "----.", "-----"
};

// Conversion function
void text_to_morse(char *text) {
    int i, len = strlen(text);

    // Loop through each character
    for (i = 0; i < len; i++) {
        // Convert to uppercase
        text[i] = toupper(text[i]);

        // Check if character is in range
        if (text[i] >= 'A' && text[i] <= 'Z') {
            // Print the corresponding Morse code
            printf("%s ", morse_table[text[i] - 'A']);
        }
        // Handle special spaces
        else if (text[i] == ' ') {
            printf("  "); // Two spaces for a word break
        }
        // Handle unknown characters
        else {
            printf("?"); // Unknown character represented by "?"
        }
    }
}

int main() {
    char text[101]; // Buffer for input text (max length 100)

    // Prompt the user for input
    printf("Enter a text message to convert to Morse code:\n");
    fgets(text, sizeof(text), stdin);

    // Convert the text to Morse code
    printf("Morse code:\n");
    text_to_morse(text);

    return 0;
}