//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void print_ascii_art(char *text) {
    int length = strlen(text);
    char ascii[5][50];

    // Define ASCII art for each character
    for (int i = 0; i < length; i++) {
        char ch = text[i];
        // Uppercase transformation if needed
        if (isalpha(ch)) {
            ch = toupper(ch);
        }

        // Initialize ASCII art representation
        switch (ch) {
            case 'A':
                strcpy(ascii[0], "   /\\   ");
                strcpy(ascii[1], "  /  \\  ");
                strcpy(ascii[2], " /____\\ ");
                strcpy(ascii[3], "/      \\");
                strcpy(ascii[4], "/        \\");
                break;
            case 'B':
                strcpy(ascii[0], " ____   ");
                strcpy(ascii[1], "|    \\  ");
                strcpy(ascii[2], "|____/  ");
                strcpy(ascii[3], "|    \\  ");
                strcpy(ascii[4], "|____/  ");
                break;
            case 'C':
                strcpy(ascii[0], "   ____ ");
                strcpy(ascii[1], "  / __ \\ ");
                strcpy(ascii[2], " | |__| |");
                strcpy(ascii[3], "  \\___/  ");
                strcpy(ascii[4], "         ");
                break;
            case 'D':
                strcpy(ascii[0], " ____   ");
                strcpy(ascii[1], "|    \\  ");
                strcpy(ascii[2], "|     | ");
                strcpy(ascii[3], "|    /  ");
                strcpy(ascii[4], "|____|  ");
                break;
            case 'E':
                strcpy(ascii[0], " ______ ");
                strcpy(ascii[1], "|      |");
                strcpy(ascii[2], "|______ ");
                strcpy(ascii[3], "|      |");
                strcpy(ascii[4], "|______|");
                break;
            case 'F':
                strcpy(ascii[0], " ______ ");
                strcpy(ascii[1], "|      |");
                strcpy(ascii[2], "|______ ");
                strcpy(ascii[3], "|      |");
                strcpy(ascii[4], "|      ");
                break;
            case 'G':
                strcpy(ascii[0], "   ____ ");
                strcpy(ascii[1], "  / __ \\ ");
                strcpy(ascii[2], " | |  | |");
                strcpy(ascii[3], "  \\__| | ");
                strcpy(ascii[4], "       | ");
                break;
            case 'H':
                strcpy(ascii[0], "|    |  |    |");
                strcpy(ascii[1], "|    |  |    |");
                strcpy(ascii[2], "|____|  |____|");
                strcpy(ascii[3], "|    |  |    |");
                strcpy(ascii[4], "|    |  |    |");
                break;
            case 'I':
                strcpy(ascii[0], "  ____  ");
                strcpy(ascii[1], "    |   ");
                strcpy(ascii[2], "    |   ");
                strcpy(ascii[3], "    |   ");
                strcpy(ascii[4], "  ____  ");
                break;
            // Add more characters as needed...
            case ' ':
            default:
                strcpy(ascii[0], "        ");
                strcpy(ascii[1], "        ");
                strcpy(ascii[2], "        ");
                strcpy(ascii[3], "        ");
                strcpy(ascii[4], "        ");
                break;
        }

        // Print the ASCII representation
        for (int j = 0; j < 5; j++) {
            printf("%s ", ascii[j]);
        }
        printf("\n");
    }
}

int main() {
    char text[100];
    
    printf("Enter text to generate ASCII art (max 100 characters): ");
    fgets(text, sizeof(text), stdin);
    
    // Remove newline character if exists
    text[strcspn(text, "\n")] = 0;

    printf("\nASCII Art Representation:\n");
    print_ascii_art(text);
    
    return 0;
}