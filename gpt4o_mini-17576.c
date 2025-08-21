//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define ASCII_HEIGHT 7 // The height of each character in the ASCII art representation

// Function to generate ASCII art representation of each character
void generateASCIIArt(char character, char art[ASCII_HEIGHT][8]) {
    switch (character) {
        case 'A':
            strcpy(art[0], "  A  ");
            strcpy(art[1], " A A ");
            strcpy(art[2], "AAAAA");
            strcpy(art[3], "A   A");
            strcpy(art[4], "A   A");
            strcpy(art[5], "     ");
            strcpy(art[6], "     ");
            break;
        case 'B':
            strcpy(art[0], "BBBB ");
            strcpy(art[1], "B   B");
            strcpy(art[2], "BBBB ");
            strcpy(art[3], "B   B");
            strcpy(art[4], "BBBB ");
            strcpy(art[5], "     ");
            strcpy(art[6], "     ");
            break;
        case 'C':
            strcpy(art[0], " CCCC");
            strcpy(art[1], "C    ");
            strcpy(art[2], "C    ");
            strcpy(art[3], "C    ");
            strcpy(art[4], " CCCC");
            strcpy(art[5], "     ");
            strcpy(art[6], "     ");
            break;
        // Add more characters as needed, following the style above.
        case 'H':
            strcpy(art[0], "H   H");
            strcpy(art[1], "H   H");
            strcpy(art[2], "HHHHH");
            strcpy(art[3], "H   H");
            strcpy(art[4], "H   H");
            strcpy(art[5], "     ");
            strcpy(art[6], "     ");
            break;
        case 'O':
            strcpy(art[0], " OOO ");
            strcpy(art[1], "O   O");
            strcpy(art[2], "O   O");
            strcpy(art[3], "O   O");
            strcpy(art[4], " OOO ");
            strcpy(art[5], "     ");
            strcpy(art[6], "     ");
            break;
        case 'L':
            strcpy(art[0], "L    ");
            strcpy(art[1], "L    ");
            strcpy(art[2], "L    ");
            strcpy(art[3], "L    ");
            strcpy(art[4], "LLLLL");
            strcpy(art[5], "     ");
            strcpy(art[6], "     ");
            break;
        case 'S':
            strcpy(art[0], " SSSS");
            strcpy(art[1], "S    ");
            strcpy(art[2], " SSSS");
            strcpy(art[3], "    S");
            strcpy(art[4], " SSSS");
            strcpy(art[5], "     ");
            strcpy(art[6], "     ");
            break;
        default:
            strcpy(art[0], "     ");
            strcpy(art[1], "     ");
            strcpy(art[2], "     ");
            strcpy(art[3], "     ");
            strcpy(art[4], "     ");
            strcpy(art[5], "     ");
            strcpy(art[6], "     ");
            break;
    }
}

// Function to convert a string to ASCII art
void stringToASCIIArt(const char* input) {
    char art[ASCII_HEIGHT][8];
    
    for (size_t i = 0; i < strlen(input); i++) {
        // Convert to uppercase
        char character = (input[i] >= 'a' && input[i] <= 'z') ? (input[i] - 'a' + 'A') : input[i];

        // Generate ASCII Art for this character
        generateASCIIArt(character, art);
        
        // Print each line of the ASCII Art
        for (int j = 0; j < ASCII_HEIGHT; j++) {
            if (strlen(art[j]) > 0) {
                printf("%s", art[j]);
            }
            printf("\n");
        }
    }
}

// Main function
int main() {
    char input[MAX_INPUT_SIZE];
    
    printf("Elementary, my dear Watson! Please provide the text to be converted to ASCII art:\n");
    if (fgets(input, MAX_INPUT_SIZE, stdin) != NULL) {
        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        printf("\nBehold the ASCII Art Representation:\n\n");
        stringToASCIIArt(input);
    } else {
        printf("Alas! Your input could not be read.\n");
    }
    
    return 0;
}