//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100
#define ASCII_HEIGHT 7
#define ASCII_WIDTH 5

const char *asciiArt[128][ASCII_HEIGHT] = {
    {' ', ' ', ' ', ' ', ' '}, // Character 0
    {' ', ' ', ' ', ' ', ' '}, // Character 1
    {' ', ' ', ' ', ' ', ' '}, // Character 2
    {' ', ' ', ' ', ' ', ' '}, // Character 3
    {' ', ' ', ' ', ' ', ' '}, // Character 4
    {' ', ' ', ' ', ' ', ' '}, // Character 5
    {' ', ' ', ' ', ' ', ' '}, // Character 6
    {' ', ' ', ' ', ' ', ' '}, // Character 7
    {' ', ' ', ' ', ' ', ' '}, // Character 8
    {' ', ' ', ' ', ' ', ' '}, // Character 9
    {' ', ' ', ' ', ' ', ' '}, // Character 10
    {' ', ' ', ' ', ' ', ' '}, // Character 11
    {' ', ' ', ' ', ' ', ' '}, // Character 12
    {' ', ' ', ' ', ' ', ' '}, // Character 13
    {' ', ' ', ' ', ' ', ' '}, // Character 14
    {' ', ' ', ' ', ' ', ' '}, // Character 15
    {' ', ' ', ' ', ' ', ' '}, // Character 16
    {' ', ' ', ' ', ' ', ' '}, // Character 17
    {' ', ' ', ' ', ' ', ' '}, // Character 18
    {' ', ' ', ' ', ' ', ' '}, // Character 19
    {' ', ' ', ' ', ' ', ' '}, // Character 20
    {' ', ' ', ' ', ' ', ' '}, // Character 21
    {' ', ' ', ' ', ' ', ' '}, // Character 22
    {' ', ' ', ' ', ' ', ' '}, // Character 23
    {' ', ' ', ' ', ' ', ' '}, // Character 24
    {' ', ' ', ' ', ' ', ' '}, // Character 25
    {' ', ' ', ' ', ' ', ' '}, // Character 26
    {' ', ' ', ' ', ' ', ' '}, // Character 27
    {' ', ' ', ' ', ' ', ' '}, // Character 28
    {' ', ' ', ' ', ' ', ' '}, // Character 29
    {' ', ' ', ' ', ' ', ' '}, // Character 30
    {' ', ' ', ' ', ' ', ' '}, // Character 31
    {' ', '_', '_', ' ', ' '},  // Character 32: Space
    {' ', '_', '_', '_', '_'},  // Character 33: !
    {' ', ' ', '_', ' ', ' '},  // Character 34: "
    {' ',  '!', '!', '!', ' '},  // Character 35: #
    // More characters like A-Z, a-z, 0-9 can be added here...
    {' ', ' ', ' ', ' ', ' '},  // To fill in unused ASCII characters
    // ...
};

void generateASCIIArt(const char *input) {
    int len = strlen(input);
    for (int row = 0; row < ASCII_HEIGHT; ++row) {
        for (int i = 0; i < len; ++i) {
            char ch = input[i];
            if (ch < 0 || ch >= 128) {
                ch = 0; // Default to space for unsupported characters
            }
            printf("%s ", asciiArt[(int)ch][row]);
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    
    // Title and prompt
    printf("Welcome to the C ASCII Art Generator!\n");
    printf("====================================\n");
    printf("Enter the text to convert it to ASCII art (max %d chars): \n", MAX_INPUT_LENGTH - 1);
    
    // Get user input
    fgets(input, MAX_INPUT_LENGTH, stdin);
    
    // Remove the newline if present
    input[strcspn(input, "\n")] = 0;
    
    // Call to the function that generates ASCII art
    generateASCIIArt(input);
    
    return 0;
}