//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the LED-like representation for ASCII characters
const char *ascii_art[95][5] = {
    {"  *  ", " * * ", "*****", " * * ", " * * "}, // A
    {"**** ", "*   *", "**** ", "*   *", "**** "}, // B
    {" *** ", "*   *", "*    ", "*   *", " *** "}, // C
    // You can continue to fill in for all ASCII characters.
    // The commented lines below are just a demonstration; please add more as needed.
    // {"..."},
    // {"..."},

    // Simple representation for space
    {"     ", "     ", "     ", "     ", "     "}, // Space
    // Characters from ! to ~
    // Ensure to have a character mapping for all characters needed.
};

// Function to print the ASCII art for a given character
void print_ascii_char(char c) {
    if (c < ' ' || c > '~') {
        printf("Character `%c` is not supported.\n", c);
        return;
    }

    int index = c - ' '; // Index in ascii_art array
    for (int i = 0; i < 5; i++) {
        printf("%s  ", ascii_art[index][i]);
    }
}

// Function to print ASCII art for the given string
void print_ascii_art(const char *text) {
    int length = strlen(text);
    for (int i = 0; i < 5; i++) { // Print 5 lines of each character
        for (int j = 0; j < length; j++) {
            print_ascii_char(text[j]);
        }
        printf("\n");  // Move to the next line after printing all characters
    }
}

int main() {
    char user_input[100]; // Buffer for user input

    printf("Welcome to the Happy ASCII Art Generator!\n");
    printf("Please enter some text to convert to ASCII art (max 99 characters):\n");
    
    fgets(user_input, 100, stdin); // Get user input
    user_input[strcspn(user_input, "\n")] = 0; // Remove newline character

    printf("\nHere is your happy ASCII art:\n\n");
    print_ascii_art(user_input); // Print the ASCII art for the input text

    printf("\nThank you for using the Happy ASCII Art Generator! Have a great day! 😊\n");
    return 0;
}