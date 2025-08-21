//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void printA(char *text, int length) {
    for(int i = 0; i < length; i++) {
        switch(text[i]) {
            case 'A':
            case 'a':
                printf("    /\\    \n");
                printf("   /  \\   \n");
                printf("  /____\\  \n");
                printf(" /      \\ \n");
                printf("/        \\ \n");
                break;
            case 'B':
            case 'b':
                printf(" ____   \n");
                printf("| __ )  \n");
                printf("|  _ \\  \n");
                printf("| |_) | \n");
                printf("|____/  \n");
                break;
            case 'C':
            case 'c':
                printf("  ____  \n");
                printf(" / ___| \n");
                printf("| |     \n");
                printf("| |___  \n");
                printf(" \\____| \n");
                break;
            case 'D':
            case 'd':
                printf(" ____   \n");
                printf("|  _ \\  \n");
                printf("| | | | \n");
                printf("| |_| | \n");
                printf("|____/  \n");
                break;
            case 'E':
            case 'e':
                printf(" _____  \n");
                printf("| ____| \n");
                printf("|  _|   \n");
                printf("| |___  \n");
                printf("|_____| \n");
                break;
            case 'F':
            case 'f':
                printf(" _____  \n");
                printf("|  ___| \n");
                printf("| |_    \n");
                printf("|  _|   \n");
                printf("|_|     \n");
                break;
            case 'G':
            case 'g':
                printf("  ____  \n");
                printf(" / ___| \n");
                printf("| |     \n");
                printf("| |___  \n");
                printf(" \\____| \n");
                break;
            case 'H':
            case 'h':
                printf(" _    _  \n");
                printf("| |  | | \n");
                printf("| |__| | \n");
                printf("|  __  | \n");
                printf("|_|  |_| \n");
                break;
            case 'I':
            case 'i':
                printf(" _____  \n");
                printf("|_   _| \n");
                printf("  | |   \n");
                printf("  | |   \n");
                printf("  |_|   \n");
                break;
            case 'J':
            case 'j':
                printf("     ___ \n");
                printf("    |__ \\ \n");
                printf("       ) |\n");
                printf("      / / \n");
                printf("     /_/  \n");
                break;
            // Add more cases for different letters
            default:
                printf("Invalid character '%c'. Cannot render.\n", text[i]);
                break;
        }
        printf("\n");
    }
}

int main() {
    char text[100];
    
    printf("Welcome to the ASCII Art Generator!! Enter your text (max 100 chars):\n");
    
    // Clear input buffer
    memset(text, 0, sizeof(text));
    
    fgets(text, sizeof(text), stdin);
    
    // Remove newline character from the end of the string
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }

    printf("\nGenerating ASCII Art for: \"%s\"\n\n", text);
    
    printA(text, strlen(text));
    
    printf("Thank you for using our ASCII Art Generator! Keep creating amazing art!\n");
    
    return 0;
}