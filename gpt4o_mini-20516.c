//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>

// Function to convert a character to ASCII art
void print_ascii_art(char c) {
    switch(c) {
        case 'A':
            printf("  A  \n");
            printf(" A A \n");
            printf("AAAAA\n");
            printf("A   A\n");
            printf("A   A\n");
            break;
        case 'B':
            printf("BBBB \n");
            printf("B   B\n");
            printf("BBBB \n");
            printf("B   B\n");
            printf("BBBB \n");
            break;
        case 'C':
            printf(" CCC \n");
            printf("C   C\n");
            printf("C    \n");
            printf("C   C\n");
            printf(" CCC \n");
            break;
        case 'D':
            printf("DDDD \n");
            printf("D   D\n");
            printf("D   D\n");
            printf("D   D\n");
            printf("DDDD \n");
            break;
        case 'E':
            printf("EEEEE\n");
            printf("E    \n");
            printf("EEEEE\n");
            printf("E    \n");
            printf("EEEEE\n");
            break;
        // Add more cases for different letters
        case 'Z':
            printf("ZZZZZ\n");
            printf("   Z \n");
            printf("  Z  \n");
            printf(" Z   \n");
            printf("ZZZZZ\n");
            break;
        case ' ':
            printf("     \n");
            printf("     \n");
            printf("     \n");
            printf("     \n");
            printf("     \n");
            break;
        default:
            printf("Unsupported character: %c\n", c);
            break;
    }
}

void generate_ascii_art(char *text) {
    int len = strlen(text);
    for (int i = 0; i < len; i++) {
        print_ascii_art(text[i]);
        printf("\n\n");
    }
}

int main() {
    char input[100];

    printf("Enter text to convert to ASCII art (max 99 characters): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input string
    input[strcspn(input, "\n")] = 0;
    
    printf("\nASCII Art Output:\n");
    generate_ascii_art(input);

    return 0;
}