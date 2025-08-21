//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 100
#define MAX_ASCII_SIZE 256

// Define the basic ASCII character
const char* asciiTable[MAX_ASCII_SIZE];

// Function to initialize ASCII art representations of characters
void initializeAsciiTable() {
    asciiTable['A'] = "  /\n / \\\n/___\\\n|   |\n|   |";
    asciiTable['B'] = "|---\n|   \\\n|---/\n|   \\\n|---/";
    asciiTable['C'] = "  ___\n / __|\n| |  \n| |__\n \\__|";
    asciiTable['D'] = "|---\\\n|   |\n|    |\n|   |\n|---/";
    asciiTable['E'] = "|---\n|   \\\n|---\\\n|   \\\n|---/";
    asciiTable['F'] = "|---\n|   \\\n|---\\\n|   \n|   ";
    asciiTable['G'] = "  ___\n / __|\n| |  \n| |__\n \\__|";
    asciiTable['H'] = "|   |\n|   |\n|---|\n|   |\n|   |";
    asciiTable['I'] = " / \\\n | |\n | |\n | |\n / \\";
    asciiTable['J'] = "   \\\n    |\n    |\n|   |\n \\__|";
    asciiTable['K'] = "|   /  \n|  / \n|/ \n|\\ \n|  \\";
    asciiTable['L'] = "|   \n|   \n|   \n|   \n|---/";
    asciiTable['M'] = "|\\   /|\n| \\_/ |\n|     |\n|     |\n|     |";
    asciiTable['N'] = "|\\   |\n| \\  |\n|  \\ |\n|   \\|\n|    |";
    asciiTable['O'] = "  _  \n / \\ \n|   |\n \\_/ \n";
    asciiTable['P'] = "|---\n|   |\n|---/\n|   \n|   ";
    asciiTable['Q'] = "  _  \n / \\ \n|   |\n \\_/ \n    \\";
    asciiTable['R'] = "|---\n|   |\n|---/\\\n|   \\\n|    ";
    asciiTable['S'] = "  __ \n / _|\n|_  \n _| |\n|___|";
    asciiTable['T'] = "|---|\n  |  \n  |  \n  |  \n  |  ";
    asciiTable['U'] = "|   |\n|   |\n|   |\n|   |\n|---|";
    asciiTable['V'] = "|   |\n|   |\n|   |\n \\ / \n  |  ";
    asciiTable['W'] = "|     |\n|  |  |\n|  |  |\n|  |  |\n|_____|";
    asciiTable['X'] = "\\   /\n \\ /\n  |\n / \\\n/   \\";
    asciiTable['Y'] = "|   |\n|   |\n \\ /\n  | \n  |  ";
    asciiTable['Z'] = "|---|\n   /\n  |\n /\n|___|";
    asciiTable[' '] = "     ";
    
    // You can extend and add more characters here...
}

// Function to create ASCII representation of a given string
void printAsciiArt(const char* input) {
    // Loop through each character in the input
    for (size_t i = 0; i < strlen(input); i++) {
        char ch = input[i];

        // Check if character is within ASCII table bounds
        if (ch >= 0 && ch < MAX_ASCII_SIZE && asciiTable[ch] != NULL) {
            printf("%s\n", asciiTable[ch]);
        } else {
            printf("?"); // Handle unsupported characters
        }
    }
}

// Function to get user input safely
void getInput(char* buffer, size_t size) {
    printf("Please enter a string (max %zu characters): ", size - 1);
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
}

int main() {
    // Initialize ASCII table
    initializeAsciiTable();

    // Create buffer for user input
    char input[MAX_INPUT_SIZE];

    // Get user input
    getInput(input, sizeof(input));

    // Print the ASCII art representation of the string
    printAsciiArt(input);

    return 0;
}