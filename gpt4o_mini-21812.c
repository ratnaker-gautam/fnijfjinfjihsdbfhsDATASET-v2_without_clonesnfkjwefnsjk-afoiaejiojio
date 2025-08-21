//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Morse code representation for each alphabet and numeral
const char *morse_code[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..",
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----."
};

// Function to convert a single character to Morse code
const char* char_to_morse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morse_code[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morse_code[c - '0' + 26]; // Offset for numbers
    }
    return " "; // For spaces and non-morse characters
}

// Function to convert a string to Morse code
void text_to_morse(const char *text) {
    printf("Morse Code: ");
    for (int i = 0; i < strlen(text); i++) {
        char c = text[i];
        if (c == ' ') {
            printf("   "); // Three spaces for word separation
        } else {
            c = toupper(c); // Convert to uppercase for Morse code
            printf("%s ", char_to_morse(c)); // Convert and print Morse code
        }
    }
    printf("\n"); // Newline at the end of Morse code
}

// Function to get user input in a lively way!
void get_input() {
    char text[100]; // Buffer for user input
    printf("Welcome to the Text to Morse Code Converter! 🚀\n");
    printf("Please enter the text you would like to convert (max 99 chars): ");
    fgets(text, sizeof(text), stdin); // Read user input
    text[strcspn(text, "\n")] = 0; // Remove newline character
    text_to_morse(text); // Convert the text to Morse code!
}

// Main function to run the program
int main() {
    while (1) { // Infinite loop to allow multiple conversions
        get_input(); // Get input and convert
        char choice[10];
        printf("Would you like to convert another text? (yes/no): ");
        fgets(choice, sizeof(choice), stdin); // Read user choice
        choice[strcspn(choice, "\n")] = 0; // Remove newline character
        if (strcasecmp(choice, "no") == 0) { // Compare without sensitivity
            printf("Thank you for using the Morse Code Converter! Goodbye! 🎉\n");
            break; // Exit loop if user chooses 'no'
        }
    }
    return 0; // Return success
}