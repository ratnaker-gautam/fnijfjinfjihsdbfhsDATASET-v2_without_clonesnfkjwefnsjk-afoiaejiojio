//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to create ASCII art from text
void createASCIIArt(char *text) {
    const char *asciiArt[10][29] = {
        {"  ___  ", " |   | ", " |   | ", " |   | ", " |___| ", "  ___  ", " |   | ", " |   | ", " |   | ", " |   | ", " |___| "},
        {"   |   ", "   |   ", "   |   ", "   |   ", "   |   ", "   |   ", "   |   ", "   |   ", "   |   ", "   |   ", "   |   "},
        {"  / \\  ", " / _ \\ ", "/ / \\ \\", "| | | |", "|_| |_|", "  ___  ", " |   | ", " |   | ", " |   | ", " |__ | ", " |___| "},
        {"  _|_  ", " |   | ", " |   | ", " |___| ", "       ", "       ", "       ", " |___| ", "  _|_  ", " |   | ", " |   | "},
        {"   _   ", "  | |  ", "  | |  ", "  |_|  ", "       ", "       ", "     | ", "   _|_  ", "  |   | ", "  |___| ", "       "},
        {"  ___  ", " / _ \\ ", "/ /_\\ \\", "|  _  |", "|_| |_|", "       ", "  ___  ", "  | |  ", "  | |  ", "  |_|  ", "       "},
        {"   _   ", "  | |  ", "  | |  ", " __| | ", "| __  |", "  | |  ", " __| | ", "|  | | |", "|  |_  |", " \\___/ ", "_______ "},
        {"  _____", " |  __ \\ ", "| |  | |", "| |  | |", "| |__| |", " \\____/", "  ___  ", " |   | ", " |   | ", " |___| ", "       "},
        {" _______ ", "|         |", "|         |", "|         |", "|_________|", "          ", "          ", "          ", "          ", "          ", "          "},
        {"   _   ", "  | |  ", "  | |  ", "  | |  ", "  |_|  ", "       ", "  | |  ", "  | |  ", "  |_|  ", "       ", "       "},
    };

    printf("\n");
    for (int i = 0; i < strlen(text); i++) {
        char ch = text[i];
        int index = -1;

        // Determine character index based on input
        if (ch >= 'A' && ch <= 'Z') {
            index = ch - 'A';  // For uppercase
        } else if (ch >= 'a' && ch <= 'z') {
            index = ch - 'a';  // For lowercase
        } else if (ch == ' ') {
            index = 10; // Space character
        }
        
        if (index != -1) {
            for (int j = 0; j < 11; j++) {
                if (index > 9) break; // Limit to ASCII letters
                if (asciiArt[index][j] != NULL) {
                    printf("%s ", asciiArt[index][j]);
                }
            }
        }
    }
    printf("\n");
}

// Main function: The sweet, sweet beginnings
int main() {
    char text[MAX_LENGTH];

    printf("To thee, dear user, lend thy ear,\n");
    printf("In fair Verona, where we lay our scene,\n");
    printf("Speak now thy name, or naught but a word clear,\n");
    printf("For we shall craft it into art seraphic sheen.\n\n");

    printf("Enter your text (up to 999 characters): ");
    fgets(text, MAX_LENGTH, stdin);
    text[strcspn(text, "\n")] = '\0';  // Remove newline character

    printf("\nBehold! The gleaming ASCII art that doth arise:\n\n");
    createASCIIArt(text); // Create and display ASCII Art

    printf("\nNow part we ways, but know this, sweet friend,\n");
    printf("Art, like love, knows not the bounds we are confined.\n");

    return 0;
}