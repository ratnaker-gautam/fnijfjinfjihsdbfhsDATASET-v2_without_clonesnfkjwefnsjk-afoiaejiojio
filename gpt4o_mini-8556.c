//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code mapping for A-Z and 0-9
const char *morse_code[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", 
    ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", 
    ".--", "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----." // 0-9
};

// Function to get Morse code equivalent of a single character
const char* get_morse_code(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morse_code[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morse_code[c - '0' + 26];
    } else if (c == ' ') {
        return " "; // Space is represented as empty
    } else {
        return ""; // Unknown character
    }
}

// Function to convert text to Morse code
void text_to_morse(const char* text) {
    printf("Morse Code: ");
    for (size_t i = 0; i < strlen(text); i++) {
        char c = text[i];
        c = toupper(c); // Convert to uppercase
        const char* morse = get_morse_code(c);
        
        if (strlen(morse) > 0) {
            // Print the morse code followed by a space, but not for spaces in text
            printf("%s ", morse);
        }
    }
    printf("\n");
}

// Main function to get user input and start conversion
int main() {
    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Thank you for using this program. It means a lot!\n");

    char input[256]; // Buffer to hold user input
    printf("Please enter a message (max 255 characters): ");
    fgets(input, sizeof(input), stdin); // Safely read input
    input[strcspn(input, "\n")] = 0; // Remove newline character from input

    printf("You entered: %s\n", input);
    text_to_morse(input);

    printf("Thank you for your time! Wishing you a wonderful day!\n");
    return 0;
}