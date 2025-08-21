//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void print_art(char *input);

void ascii_art(char character, int size) {
    char art[10][40];
    
    switch(character) {
        case 'A':
            strcpy(art[0], "    /\\    ");
            strcpy(art[1], "   /  \\   ");
            strcpy(art[2], "  /____\\  ");
            strcpy(art[3], " /      \\ ");
            strcpy(art[4], "/        \\");
            break;
        case 'B':
            strcpy(art[0], " ____     ");
            strcpy(art[1], "|    \\    ");
            strcpy(art[2], "|____/    ");
            strcpy(art[3], "|    \\    ");
            strcpy(art[4], "|____/    ");
            break;
        case 'C':
            strcpy(art[0], "  ____    ");
            strcpy(art[1], " / __ \\   ");
            strcpy(art[2], "| |       ");
            strcpy(art[3], " \\____/   ");
            break;
        // Add more cases for other characters as needed
        default:
            strcpy(art[0], "Unknown   ");
            strcpy(art[1], "Character  ");
            strcpy(art[2], "ASCII Art  ");
            strcpy(art[3], "Unavailable ");
            break;
    }
    
    // Print the ASCII art for the specified character
    for (int i = 0; i < size; i++) {
        if (strlen(art[i]) > 0)
            printf("%s\n", art[i]);
    }
}

void print_art(char *input) {
    int size = 5; // Set the number of lines for each character representations

    for (int i = 0; i < strlen(input); i++) {
        char character = input[i];
        if (character >= 'A' && character <= 'C') {
            ascii_art(character, size); // Call function for each character
        } else if (character == ' ') {
            printf("\n"); // Print a new line for space
        } else {
            printf("Character %c is not supported yet.\n", character);
        }
    }
}

int main() {
    char input[100];
    
    printf("Enter a string (only A, B, C) to generate ASCII art: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = 0; 

    printf("\nGenerating ASCII art...\n");
    print_art(input);
    
    return 0;
}