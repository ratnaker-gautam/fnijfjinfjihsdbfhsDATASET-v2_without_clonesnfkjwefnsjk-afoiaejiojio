//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void printAsciiArt(char *text) {
    char *ascii[128];
    
    // Basic ASCII representations for A-Z
    ascii['A'] = "    /\\    \n   /  \\   \n  / /\\ \\  \n / ____ \\ \n/ /    \\ \\\n";
    ascii['B'] = " ____   \n| __ )  \n|  _ \\  \n| |_) | \n|____/  \n";
    ascii['C'] = "  _____  \n / ____| \n| |      \n| |      \n \\_____| \n";
    ascii['D'] = " _____   \n|  __ \\  \n| |  | | \n| |  | | \n|_____/  \n";
    ascii['E'] = " _____  \n| ____| \n|  _|   \n| |___  \n|_____| \n";
    ascii['F'] = " _____  \n|  ___| \n| |_    \n|  _|   \n|_|     \n";
    ascii['G'] = "  _____  \n / ____| \n| |  __  \n| | |_ | \n \\____|  \n";
    ascii['H'] = " _   _   \n| | | |  \n| |_| |  \n|  _  |  \n|_| |_|  \n";
    ascii['I'] = " _____  \n|_   _| \n  | |   \n  | |   \n |_|    \n";
    ascii['J'] = "      _  \n     | | \n     | | \n _   | | \n|_|  |_| \n";
    ascii['K'] = " _  __  \n| |/ /  \n| ' /   \n| . \\   \n|_|\\_\\  \n";
    ascii['L'] = " _      \n| |     \n| |     \n| |___  \n|_____| \n";
    ascii['M'] = " __  __   \n|  \\/  |  \n| |\\/| |  \n| |  | |  \n|_|  |_|  \n";
    ascii['N'] = " _  _    \n| \\ | |  \n|  \\| |  \n| |\\  |  \n|_| \\_|  \n";
    ascii['O'] = "  ___   \n / _ \\  \n| | | | \n| |_| | \n \\___/  \n";
    ascii['P'] = " ____   \n|  _ \\  \n| |_) | \n|  __/  \n|_|     \n";
    ascii['Q'] = "  ___   \n / _ \\  \n| | | | \n| |_| | \n \\___/  \n";
    ascii['R'] = " ____   \n|  _ \\  \n| |_) | \n|  _ <  \n|_| \\_\\ \n";
    ascii['S'] = "  ___   \n / _ \\  \n| | | | \n| |_| | \n \\___/  \n";
    ascii['T'] = " _____   \n|_   _|  \n  | |    \n  | |    \n  |_|    \n";
    ascii['U'] = " _   _   \n| | | |  \n| | | |  \n| |_| |  \n \\___/   \n";
    ascii['V'] = " __     __ \n \\ \\   / / \n  \\ \\_/ /  \n   \\   /   \n    |_|    \n";
    ascii['W'] = " _        _  \n| |      | | \n| |      | | \n| |      | | \n|_|______|_| \n";
    ascii['X'] = " __   __  \n \\ \\ / /  \n  \\ V /   \n   > <    \n  /_/ \\_\\ \n";
    ascii['Y'] = " __     __ \n \\ \\   / / \n  \\ \\_/ /  \n   \\   /   \n    |_|    \n";
    ascii['Z'] = " ______  \n|___  /  \n   / /   \n  / /    \n /_/     \n";

    // Iterate through each character of the text
    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];
        if (c >= 'A' && c <= 'Z') {
            printf("%s", ascii[c]);
        } else if (c >= 'a' && c <= 'z') {
            c = c - ('a' - 'A'); // Convert to uppercase
            printf("%s", ascii[c]);
        } else if (c == ' ') {
            printf("\n");
        } else {
            printf("Character '%c' not supported in ASCII Art.\n", c);
        }
    }
}

int main() {
    char inputText[256];

    printf("Enter a string in uppercase letters (A-Z) or lowercase letters (a-z):\n");
    // Getting user input
    fgets(inputText, sizeof(inputText), stdin);
  
    // Remove new line character from input
    inputText[strcspn(inputText, "\n")] = 0;

    printf("\nASCII Art Representation:\n");
    printAsciiArt(inputText);

    return 0;
}