//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_shocked_face() {
    printf("    .--.\n");
    printf("   |o_o |\n");
    printf("   |:_/ |\n");
    printf("  //   \\ \\\n");
    printf(" (|     | )\n");
    printf(" /'\\_   _/`\\\n");
    printf(" \\___)=(___/\n");
}

void generate_ascii_art(const char *input) {
    printf("\nHere's the shocked ASCII art representation of your input:\n\n");
    for (int i = 0; input[i] != '\0'; i++) {
        switch (input[i]) {
            case 'a': case 'A':
                printf("   .|.  \n  /_  _\\ \n /      \\ \n \\  ()  / \n  `-..-' \n");
                break;
            case 'b': case 'B':
                printf("  |\\   |\\ \n  | \\  | \\\n  |__| |__|\n  |  | |  |\n  |  | |  |\n");
                break;
            case 'c': case 'C':
                printf("    __ \n   /   \\\n  |     \n   \\__  \n      \\ \n");
                break;
            case 'd': case 'D':
                printf("    __  \n   |  \\\n   |   \\\n   |__..|\n");
                break;
            case 'e': case 'E':
                printf("   ____ \n  | ____|\n  |  __|\n  | |__ \n  |____|\n");
                break;
            case 'f': case 'F':
                printf("   ____  \n  |  __| \n  | |    \n  | |__  \n  |____| \n");
                break;
            case 'g': case 'G':
                printf("   ____  \n  |  __| \n  | |__  \n  |  __| \n   \\__|  \n");
                break;
            // Additional characters can be added for complete support
            default:
                printf("   %c%c \n", input[i], input[i]);
                break;
        }
    }
}

int main() {
    char input[256];

    printf("Welcome to the Text to ASCII Art Generator!\n");
    print_shocked_face();

    printf("Please enter a string to convert it to ASCII art: ");
    
    // Get user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character from input string, if present
        input[strcspn(input, "\n")] = '\0';
    } else {
        printf("Error reading input!\n");
        return 1;
    }

    // Generate ASCII art
    generate_ascii_art(input);
    
    printf("\nThank you for using the ASCII Art Generator! Enjoy your day!\n");
    return 0;
}