//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256
#define MAX_LINE_LENGTH 100

void print_ascii_art(char *str) {
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        switch (str[i]) {
            case 'a':
            case 'A':
                printf("     _  \n"
                       "    / \\\n"
                       "   / _ \\\n"
                       "  /_/ \\_\\\n"
                       "         \n");
                break;
            case 'b':
            case 'B':
                printf("    ____  \n"
                       "   | __ ) \n"
                       "   |  _ \\ \n"
                       "   | |_) |\n"
                       "   |____/ \n");
                break;
            case 'c':
            case 'C':
                printf("     _____ \n"
                       "    / ____|\n"
                       "   | |     \n"
                       "   | |     \n"
                       "    \\_____|\n");
                break;
            case 'd':
            case 'D':
                printf("    ____  \n"
                       "   |  _ \\ \n"
                       "   | | | |\n"
                       "   | |_| |\n"
                       "    \\____|\n");
                break;
            case 'e':
            case 'E':
                printf("   _____ \n"
                       "  |  ___|\n"
                       "  | |_   \n"
                       "  |  _|  \n"
                       "  |_|    \n");
                break;
            // Additional characters can be added similarly in the 'case' structure.

            // For demo, we can add a default case which prints a space for unsupported characters
            default:
                printf("        \n");
                break;
        }
    }
    printf("\n\n");
}

void welcome_message() {
    printf("Welcome to the C Text to ASCII Art Generator!\n");
    printf("Enter a string (max 255 characters) to see its ASCII art representation.\n");
    printf("Press Ctrl+C to exit the program.\n\n");
}

int main() {
    char input[MAX_INPUT];

    welcome_message();

    while (1) {
        printf("Input: ");
        fgets(input, MAX_INPUT, stdin);

        // Remove newline character from the input
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Print the ASCII art for input string
        printf("\nASCII Art Representation:\n");
        print_ascii_art(input);
    }

    return 0;
}