//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 100
#define ASCII_HEIGHT 8
#define ASCII_WIDTH 5

// Character to ASCII mapping
char asciiArt[128][ASCII_HEIGHT][ASCII_WIDTH + 1] = {
    // Define ASCII representations for characters A to Z
    ['A'] = {"  /\\" , " /__\\" , "/    \\" , "|    |" , "|    |" , "|    |" , "|    |" , "|    |"},
    ['B'] = {"|\\   \\" , "| \\   \\" , "| |\\   \\" , "| | \\   \\" , "| |   |" , "| |   |" , "| |___|" , "|_____|"},
    ['C'] = {"  ____ " , " / __ \\" , "| |  | |" , "| |  | |" , "| |__| |" , " \\____/" , "       " , "       "},
    ['D'] = {"|\\   \\" , "| \\   \\" , "| |\\   \\" , "| | \\   \\" , "| |   |" , "| |   |" , "| H___|" , "|_____|"},
    // More characters can be added here...
    
    // Define empty representations for unused characters
    [' '] = {"     " , "     " , "     " , "     " , "     " , "     " , "     " , "     "},
    ['\n'] = {"     " , "     " , "     " , "     " , "     " , "     " , "     " , "     "},
};

// Function to generate ASCII art for a given string
void generateAsciiArt(const char *input) {
    for (int row = 0; row < ASCII_HEIGHT; row++) {
        for (int i = 0; i < strlen(input); i++) {
            char currentChar = input[i];
            if (currentChar >= 0 && currentChar < 128){ // Check for valid ASCII range
                printf("%s", asciiArt[currentChar][row]);
            }
        }
        printf("\n");
    }
}

// Main program
int main() {
    char input[MAX_INPUT_SIZE];

    printf("Enter a string to convert to ASCII art (max %d characters): ", MAX_INPUT_SIZE - 1);
    if (fgets(input, MAX_INPUT_SIZE, stdin) != NULL) {
        // Removing newline character from input if exists
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        printf("\nASCII Art:\n");
        generateAsciiArt(input);
    }

    return 0;
}