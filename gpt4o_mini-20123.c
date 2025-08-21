//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void printASCIIArt(char *text) {
    // Dictionary of characters and their ASCII art representations
    const char *asciiChar[][5] = {
        {"A",  "  /\\  ", " /  \\ ", "/____\\", "|    |", "|    |"},
        {"B",  "|\\    ", "| \\   ", "|  |  ", "| /\\  ", "|/  \\ "},
        {"C",  "  ____", " /    ", "|     ", " \\__  ", "    \\ "},
        {"D",  "|\\    ", "| \\   ", "|  |  ", "|  |  ", "|_/   "},
        {"E",  "|\\____", "|\\    ", "| \\   ", "|  \\  ", "|____\\"},
        {"F",  "|\\____", "|\\    ", "| \\   ", "|  \\  ", "|     "},
        {"G",  "  ____", " /    ", "|  __ ", " \\__| ", "      "},
        {"H",  "|\\    |", "| \\   |", "|  |  |", "|  |  |", "|  |  |"},
        {"I",  "  ___  ", "   |   ", "   |   ", "   |   ", "  |_|  "},
        {"J",  "       |", "       |", "       |", "|\\   / ", " \\\\_/  "},
        {"K",  "|\\    /", "| \\  / ", "|  \\/  ", "| /\\   ", "|/  \\  "},
        {"L",  "|\\       ", "| \\      ", "|  \\     ", "|   \\    ", "|____\\ "},
        {"M",  "|\\     /|", "| \\   / |", "|  \\_/  |", "|       |", "|       |"},
        {"N",  "|\\     /|", "| \\   / |", "|  \\_/  |", "|       |", "|       |"},
        {"O",  "  /\\   ", " /  \\  ", "/____\\ ", "\\    / ", " \\/        "},
        {"P",  "|\\     ", "| \\    ", "|  \\   ", "|   |  ", "|__/   "},
        {"Q",  "  /\\   ", " /  \\  ", "/____\\ ", "\\    / ", " \\/\\_\\ "},
        {"R",  "|\\     ", "| \\    ", "|  \\   ", "|   |  ", "|__/   "},
        {"S",  "  ____", " /    ", "|____ ", "     \\ ", "\\____/ "},
        {"T",  "|\\______|", "    |  |", "    |  |", "    |  |", "    |  |"},
        {"U",  "|\\    / |", "| \\  /  |", "|  \\/   |", "|       |", "|_______|"},
        {"V",  "|\\     /|", "| \\   / |", "|  \\ /  |", "|   |   |", "|   |   |"},
        {"W",  "|\\       |", "| \\     |", "|  \\___/", "|      |", "|      |"},
        {"X",  "|\\  /|", "| \\/ |", "|  / |", "|_/  |", "|    |"},
        {"Y",  "|\\   /|", "| \\ / |", "|  |  |", "|  |  |", "|  |  |"},
        {"Z",  "|\\____", "    /  ", "   /   ", "  /    ", "|____/ "},
        {" ",  "       ", "       ", "       ", "       ", "       "},
    };
    
    // Array to store ASCII art groups
    char output[7][500] = {0};
    
    // Process each character of the input text
    for (int i = 0; text[i] != '\0'; i++) {
        char currentChar[2] = {text[i], '\0'};
        for (int j = 0; j < sizeof(asciiChar) / sizeof(asciiChar[0]); j++) {
            if (strcmp(currentChar, asciiChar[j][0]) == 0) {
                for (int k = 0; k < 5; k++) {
                    strcat(output[k], asciiChar[j][k]);
                    strcat(output[k], "  ");  // spacing
                }
                break;
            }
        }
    }
    
    // Print the final ASCII Art representation
    for (int i = 0; i < 5; i++) {
        printf("%s\n", output[i]);
    }
}

int main() {
    char input[100];
    
    printf("Enter text to convert to ASCII art: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input
    input[strcspn(input, "\n")] = 0;

    printf("\nASCII Art Representation:\n");
    printASCIIArt(input);
    
    return 0;
}