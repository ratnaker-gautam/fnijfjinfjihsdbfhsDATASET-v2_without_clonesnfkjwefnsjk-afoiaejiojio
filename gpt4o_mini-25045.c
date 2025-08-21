//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Morse code mappings for letters and digits
const char *morse_code[] = {
    "A", ".-", 
    "B", "-...", 
    "C", "-.-.", 
    "D", "-..", 
    "E", ".", 
    "F", "..-.", 
    "G", "--.", 
    "H", "....", 
    "I", "..", 
    "J", ".---", 
    "K", "-.-", 
    "L", ".-..", 
    "M", "--", 
    "N", "-.", 
    "O", "---", 
    "P", ".--.", 
    "Q", "--.-", 
    "R", ".-.", 
    "S", "...", 
    "T", "-", 
    "U", "..-", 
    "V", "...-", 
    "W", ".--", 
    "X", "-..-", 
    "Y", "-.--", 
    "Z", "--..", 
    "0", "-----", 
    "1", ".----", 
    "2", "..---", 
    "3", "...--", 
    "4", "....-", 
    "5", ".....", 
    "6", "-....", 
    "7", "--...", 
    "8", "---..", 
    "9", "----."
};

// Define the maximum size for the input text
#define MAX_INPUT_SIZE 256

// Function to convert a character to Morse code
const char* char_to_morse(char c) {
    // Convert character to uppercase
    c = toupper(c);

    // Iterate through the Morse code mapping to find the corresponding value
    for (int i = 0; i < sizeof(morse_code) / sizeof(morse_code[0]); i += 2) {
        if (morse_code[i][0] == c) {
            return morse_code[i + 1];
        }
    }
    // Return null if character not found
    return NULL;
}

// Function to convert a string to Morse code
void text_to_morse(const char* text) {
    for (size_t i = 0; i < strlen(text); ++i) {
        if (text[i] == ' ') {
            printf(" / ");  // Space between words
        } else {
            const char* morse = char_to_morse(text[i]);
            if (morse != NULL) {
                printf("%s ", morse);
            } else {
                printf("? ");  // Indicate unknown character
            }
        }
    }
    printf("\n");  // End of Morse code translation
}

// Function to get user input
void get_user_input(char* input) {
    printf("Enter text to convert to Morse Code: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    // Remove the newline character from fgets
    input[strcspn(input, "\n")] = 0;
}

int main() {
    char input[MAX_INPUT_SIZE];
    
    // Get user input
    get_user_input(input);
    
    // Convert input text to Morse code
    printf("Morse code:\n");
    text_to_morse(input);

    // End of program
    return 0;
}