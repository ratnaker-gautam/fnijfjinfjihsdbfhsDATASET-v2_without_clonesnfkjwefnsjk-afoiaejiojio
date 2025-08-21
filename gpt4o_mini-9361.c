//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Morse Code Mapping
#define SIZE 36

char *morse_code[SIZE][2] = {
    {"A", ".-"},     {"B", "-..."},   {"C", "-.-."},   {"D", "-.."},
    {"E", "."},      {"F", "..-."},   {"G", "--."},    {"H", "...."},
    {"I", ".."},     {"J", ".---"},   {"K", "-.-"},    {"L", ".-.."},
    {"M", "--"},     {"N", "-."},     {"O", "---"},    {"P", ".--."},
    {"Q", "--.-"},   {"R", ".-."},     {"S", "..."},    {"T", "-"},
    {"U", "..-"},    {"V", "...-"},   {"W", ".--"},    {"X", "-..-"},
    {"Y", "-.--"},   {"Z", "--.."},
    {"0", "-----"},  {"1", ".----"},  {"2", "..---"},  {"3", "...--"},
    {"4", "....-"},  {"5", "....."},  {"6", "-...."},  {"7", "--..."},
    {"8", "---.."},  {"9", "----."}
};

// Function to convert text to Morse code
void text_to_morse(const char *text) {
    printf("🚨 SHOCKING TEXT TO MORSE CONVERSION! 🚨\n");
    printf("Input Text: %s\n", text);
    printf("Morse Code: ");

    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];
        // Convert to uppercase for uniformity
        if (c >= 'a' && c <= 'z') 
            c = c - 'a' + 'A';

        if (c >= 'A' && c <= 'Z') { 
            printf("%s ", morse_code[c - 'A'][1]);
        } else if (c >= '0' && c <= '9') {
            printf("%s ", morse_code[c - '0' + 26][1]);
        } else if (c == ' ') {
            printf("/ "); // Using "/" to signify space
        } else {
            printf("❌ "); // Invalid character
        }
    }
    printf("\n");
}

// Main function
int main() {
    char input_text[256];

    // Taking user input for a text
    printf("Enter a text to convert to Morse Code: ");
    fgets(input_text, sizeof(input_text), stdin);

    // Strip newline from input
    input_text[strcspn(input_text, "\n")] = 0;

    // Handle empty input scenario
    if (strlen(input_text) == 0) {
        printf("😱 WOW! You entered an empty string! Please provide some text!\n");
        return 1;
    }

    // Call the converter
    text_to_morse(input_text);

    printf("🎉 Conversion Complete! Enjoy your Morse Code! 🎉\n");
    return 0;
}