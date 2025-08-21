//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to create ASCII art for a given character
void print_char(char c) {
    switch(c) {
        case 'a':
        case 'A':
            printf("   /\\   \n");
            printf("  /__\\  \n");
            printf(" /    \\ \n");
            printf("/______\\\n");
            break;
        case 'b':
        case 'B':
            printf("|\\     \n");
            printf("| \\____ \n");
            printf("| |    | \n");
            printf("|/____/ \n");
            break;
        case 'c':
        case 'C':
            printf("  ____  \n");
            printf(" / ___| \n");
            printf("| |     \n");
            printf(" \\____| \n");
            break;
        case 'd':
        case 'D':
            printf("|\\      \n");
            printf("| \\____ \n");
            printf("| |    | \n");
            printf("|/____/ \n");
            break;
        case 'e':
        case 'E':
            printf(" ______ \n");
            printf("|  ____|\n");
            printf("| |__   \n");
            printf("|____|  \n");
            break;
        case 'f':
        case 'F':
            printf(" _____  \n");
            printf("|  ___| \n");
            printf("| |     \n");
            printf("|_|     \n");
            break;
        // Add more characters if needed
        case ' ':
            printf("      \n");
            break;
        default:
            printf("?");  // Unknown character
            break;
    }
}

// Function to print ASCII art of the entire string
void print_ascii_art(const char *text) {
    int length = strlen(text);
    for (int i = 0; i < 5; i++) { // 5 lines of ASCII art per character
        for (int j = 0; j < length; j++) {
            switch(text[j]) {
                case 'a':
                case 'A':
                    if (i == 0) printf("   /\\   ");
                    else if (i == 1) printf("  /__\\  ");
                    else if (i == 2) printf(" /    \\ ");
                    else if (i == 3) printf("/______\\");
                    else printf("        ");
                    break;
                case 'b':
                case 'B':
                    if (i == 0) printf("|\\     ");
                    else if (i == 1) printf("| \\____ ");
                    else if (i == 2) printf("| |    | ");
                    else if (i == 3) printf("|/____/ ");
                    else printf("        ");
                    break;
                case 'c':
                case 'C':
                    if (i == 0) printf("  ____  ");
                    else if (i == 1) printf(" / ___| ");
                    else if (i == 2) printf("| |     ");
                    else if (i == 3) printf(" \\____| ");
                    else printf("        ");
                    break;
                // Continue similar cases for each character...
                case ' ':
                    printf("        ");
                    break;
                default:
                    printf(" ?      ");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    char input[100];
    printf("Welcome to the Exciting ASCII Art Generator!\n");
    printf("Please enter some text (max 99 characters): ");
    
    // Taking input
    fgets(input, sizeof(input), stdin);
    
    // Removing the newline character from input (if any)
    input[strcspn(input, "\n")] = 0;
    
    printf("\nHere is your text in ASCII art!\n");
    print_ascii_art(input);
    
    printf("\nHope you enjoyed this ASCII art generation!\n");
    return 0;
}