//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code mappings for A-Z and 0-9
char *morse_code[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-..-", // A - J
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", // K - T
    "...-", ".--", "-..-", "-.--", "--..", "-----", ".----", "..---", "...--", "....-", // U - Z, 0 - 4
    ".....", "-....", "--...", "---..", "----."
};

// Function to print the Morse code message
void print_morse_code(const char *text) {
    for (size_t i = 0; i < strlen(text); i++) {
        char ch = text[i];

        // Check if character is alphabetical or numerical
        if (ch >= 'A' && ch <= 'Z') {
            printf("%s ", morse_code[ch - 'A']);
        } else if (ch >= 'a' && ch <= 'z') {
            printf("%s ", morse_code[ch - 'a']);
        } else if (ch >= '0' && ch <= '9') {
            printf("%s ", morse_code[ch - '0' + 26]); // shift for numbers
        } else if (ch == ' ') {
            printf(" / "); // space in Morse code
        } else {
            printf("? "); // unknown character
        }
    }
    printf("\n");
}

// Main function to control the flow
int main() {
    char input[256];

    printf("Welcome to the Text to Morse Code Converter! 🎉\n");
    printf("Type a message and watch it transform into Morse Code magic! ✨\n");
    printf("You can type a mix of letters and numbers. Enter 'exit' to leave! 🚪\n\n");

    while (1) {
        printf("Enter your text: ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Check if user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Text to Morse Code Converter! Goodbye! 👋\n");
            break;
        }

        // Ensure the input is not empty
        if (strlen(input) > 0) {
            printf("Morse Code: ");
            print_morse_code(input);
            printf("\n");
        } else {
            printf("You didn't enter anything. Try again! 😅\n");
        }
    }

    return 0;
}