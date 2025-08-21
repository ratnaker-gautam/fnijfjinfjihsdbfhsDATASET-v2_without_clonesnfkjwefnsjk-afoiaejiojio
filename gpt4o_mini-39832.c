//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define ASCII_ART_WIDTH 80
#define ASCII_ART_HEIGHT 20

// Function to convert character to ASCII art
void char_to_ascii_art(char ch, char art[ASCII_ART_HEIGHT][ASCII_ART_WIDTH]) {
    switch(toupper(ch)) {
        case 'A':
            strcpy(art[0], "    /\\    ");
            strcpy(art[1], "   /  \\   ");
            strcpy(art[2], "  /_\\_\\   ");
            strcpy(art[3], " /      \\ ");
            strcpy(art[4], "/________\\");
            break;
        case 'B':
            strcpy(art[0], " ______   ");
            strcpy(art[1], "|     \\  ");
            strcpy(art[2], "|_____/  ");
            strcpy(art[3], "|     \\  ");
            strcpy(art[4], "|______| ");
            break;
        // Add cases for all characters you want to support
        default:
            strcpy(art[0], "          ");
            strcpy(art[1], "          ");
            strcpy(art[2], "          ");
            strcpy(art[3], "          ");
            strcpy(art[4], "          ");
            break;
    }
}

// Function to convert input string to ASCII art
void string_to_ascii_art(const char *input) {
    char art[ASCII_ART_HEIGHT][ASCII_ART_WIDTH];
    
    for (int i = 0; i < strlen(input); i++) {
        char_to_ascii_art(input[i], art);
        
        // Print ASCII art for current character
        for (int j = 0; j < ASCII_ART_HEIGHT; j++) {
            printf("%s  ", art[j]);
        }
        printf("\n");
    }
}

void futuristic_style() {
    printf("===================================================\n");
    printf("                 ASCII ART GENERATOR               \n");
    printf("             A Technological Wonder of the Future   \n");
    printf("===================================================\n");
}

void input_prompt() {
    printf("Enter text to convert to ASCII art (Max %d characters): ", MAX_INPUT_SIZE);
}

int main() {
    char input[MAX_INPUT_SIZE];

    futuristic_style();
    input_prompt();

    // Get user input
    fgets(input, MAX_INPUT_SIZE, stdin);
    
    // Replace newline character with null terminator (if it exists)
    input[strcspn(input, "\n")] = 0;
    
    // Generate ASCII art from input
    string_to_ascii_art(input);

    printf("===================================================\n");
    printf("                 Thank you for using!              \n");
    printf("===================================================\n");

    return 0;
}