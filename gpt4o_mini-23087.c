//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a scale for the ASCII art
#define WIDTH 20
#define HEIGHT 10

// Function to convert a character to its ASCII representation
int charToASCII(char c) {
    return (int)c;
}

// Function to generate ASCII art for a given character
void generateASCIIArt(char c) {
    int asciiValue = charToASCII(c);
    
    // Simple pattern based on ASCII value
    printf("ASCII Art for character '%c' (ASCII: %d)\n", c, asciiValue);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j < (asciiValue % WIDTH)) {
                printf("#"); // Represent the character with hashes
            } else {
                printf(" "); // Space for the rest
            }
        }
        printf("\n");
    }
}

// Function to display the menu and get the user choice
char displayMenu() {
    char choice;
    printf("\n=== ASCII Art Generator ===\n");
    printf("Enter a character to generate ASCII art (or 'q' to quit): ");
    choice = getchar();
    
    // Clear the buffer
    while (getchar() != '\n'); 
    return choice;
}

// Main function
int main() {
    char choice;

    printf("Welcome to the ASCII Art Generator!\n");
    
    while (1) {
        choice = displayMenu(); // Display menu and get user choice

        if (choice == 'q' || choice == 'Q') {
            printf("Exiting the program. Goodbye!\n");
            break; // Exit the loop if choice is 'q'
        }

        // Check if the input is a single character
        if (choice >= ' ' && choice <= '~') {
            generateASCIIArt(choice); // Generate ASCII art for the chosen character
        } else {
            printf("Invalid input. Please enter a printable character.\n");
        }
    }

    return 0;
}