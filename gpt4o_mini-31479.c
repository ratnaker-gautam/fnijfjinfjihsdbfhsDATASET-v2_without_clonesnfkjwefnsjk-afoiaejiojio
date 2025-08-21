//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: brave
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100

// Simple dictionary for ASCII representation
const char *asciiArtMap[36][5] = {
    {"  __  ", " / /\\ ", "/ /  \\", "\\ \\__/ ", " \\____/"},
    {"  __  ", " /   |", " | | |", " | | |", " |_|_|"},
    {"  ___ ", " | __|", " |__ \\"," |___/", "       "},
    {"  __  ", " |  \\ |", " |  | |", " |  / |", " |__/_|"},
    {"  _  ", " | |_", " |_  |", "  _| |", " |___|"},
    {"  _  ", " | |_", " |  _|", " | |  ", " |_|  "},
    {"  ___ ", " | __|", " |  _|"," | |  ", " |_|  "},
    {"  ___ ", " |  _|", " | | |"," |_|  ", "      "},
    {"  _  ", " | | ", " |_| |", " | \\ |", " |_|_|"},
    {"  ___ ", " | _ |", " |  | |", " |_|   ", "       "},
    {"  __  ", " |  \\/", " |_|  ", "      ", "      "},
    {"  ___ ", " |  \\/", " |\\   ", " |_|  ", "      "},
    {"     ", " |   |", " ____|", "     |", "__   |"},
    {"     ", "  \\  /", " |   |", " |_|  |", "      "},
    {"  __  ", " |  \\ ", " |__/ ", "      ", "      "},
    {" __   ", "|  \\  ", "| | | |", " | |  ", "|_|_|"},
    {"   |    ", "  | |   ", "   |    ", "| |    |"," |   |_|"},
    {"  |_|  ", " | | |", " | |_|", "  \\___|", "      "},
    {"      ", "  | | | ", "   |\\| ", " | |  |", "   |_|  "},
    {"  __  ", " |  \\ ", " | . \\", " |_   |", "|_|_   |"},
    {" |\\  | ", " | |\\ |", " | | | |", "| \\| | |", "|__|___|" }, 
    {"      ", "      ", "   |   ", "  | |  |", "     |  "},
};

// Function to print ASCII art
void printAsciiArt(const char *input) {
    int len = strlen(input);
    for (int row = 0; row < 5; row++) {
        for (int i = 0; i < len; i++) {
            char ch = input[i];
            if (ch >= 'a' && ch <= 'z') {
                printf("%s ", asciiArtMap[ch - 'a'][row]);
            } else if (ch >= 'A' && ch <= 'Z') {
                printf("%s ", asciiArtMap[ch - 'A'][row]);
            } else if (ch >= '0' && ch <= '9') {
                printf("%s ", asciiArtMap[ch - '0' + 26][row]);
            } else {
                printf("      "); // placeholder for unsupported characters
            }
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string to convert to ASCII Art (max 99 characters): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character
    input[strcspn(input, "\n")] = '\0';

    printf("\nASCII Art Representation:\n\n");
    printAsciiArt(input);

    return 0;
}