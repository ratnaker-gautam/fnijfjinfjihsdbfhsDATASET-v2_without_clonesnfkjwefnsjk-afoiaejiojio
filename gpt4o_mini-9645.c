//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>

void print_char_art(char ch) {
    switch (ch) {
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
        case 'F':
            printf("FFFFF\n");
            printf("F    \n");
            printf("FFFFF\n");
            printf("F    \n");
            printf("F    \n");
            break;
        case 'G':
            printf(" GGGG\n");
            printf("G    \n");
            printf("G  GG\n");
            printf("G   G\n");
            printf(" GGGG\n");
            break;
        case ' ':  // Handle space
            printf("     \n");
            printf("     \n");
            printf("     \n");
            printf("     \n");
            printf("     \n");
            break;
        default:
            printf("Unknown character: %c\n", ch); // Handling unexpected characters
            break;
    }
}

void print_text_in_art(const char *text) {
    for (int i = 0; i < strlen(text); i++) {
        char ch = text[i];
        // Convert lowercase to uppercase for uniformity
        if (ch >= 'a' && ch <= 'z') {
            ch -= 32;  // Convert to uppercase
        }
        print_char_art(ch);
        printf("\n"); // Add a newline between characters
    }
}

int main() {
    char text[256];
    
    printf("Enter text to convert to ASCII art (max 255 characters): ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = 0; // Remove the newline character

    printf("\nASCII Art Representation:\n");
    print_text_in_art(text);
    
    return 0;
}