//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert a character to its ASCII art representation
void printASCIIArt(char c) {
    switch(c) {
        case 'A':
        case 'a':
            printf("    /\   \n");
            printf("   /  \\  \n");
            printf("  /____\\ \n");
            printf(" /      \\ \n");
            printf("/        \\ \n");
            break;
        case 'B':
        case 'b':
            printf(" ____   \n");
            printf("|    \\  \n");
            printf("|____/  \n");
            printf("|    \\  \n");
            printf("|____/  \n");
            break;
        case 'C':
        case 'c':
            printf("  ____  \n");
            printf(" / __ \\ \n");
            printf("/ /  \\ \\ \n");
            printf("\\ \\__/ / \n");
            printf(" \\____/  \n");
            break;
        case 'D':
        case 'd':
            printf(" ____   \n");
            printf("|    \\  \n");
            printf("|     | \n");
            printf("|    /  \n");
            printf("|____/  \n");
            break;
        case 'E':
        case 'e':
            printf(" ____   \n");
            printf("| ___|  \n");
            printf("|___ \\  \n");
            printf("|___) | \n");
            printf("|____/  \n");
            break;
        case ' ':
            printf("        \n");
            break;
        default:
            printf("Character not supported.\n");
            break;
    }
}

// Function to display ASCII art for a string
void printStringInASCIIArt(const char *str) {
    for (int i = 0; i < strlen(str); i++) {
        printASCIIArt(str[i]);
        printf("\n");
    }
}

int main() {
    char input[100];

    printf("Enter a string (max 100 characters): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';
    
    printf("\nASCII Art Representation:\n");
    printStringInASCIIArt(input);
    
    return 0;
}