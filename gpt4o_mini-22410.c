//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1000
#define ASCII_START 32 // Starting ASCII printable character
#define ASCII_END 126  // Ending ASCII printable character
#define ASCII_RANGE (ASCII_END - ASCII_START + 1)

void print_ascii_art(const char *text) {
    int len = strlen(text);
    for (int i = 0; i < len; i++) {
        char c = text[i];
        // Checking if character is within printable ASCII range
        if (c >= ASCII_START && c <= ASCII_END) {
            printf("ASCII Art for '%c':\n", c);
            printf("  _____  \n");
            if (c == 'A') {
                printf(" /  _  \\ \n");
                printf(" | | | | |\n");
                printf(" | |_| | |\n");
                printf(" |_____/  \n");
            } else if (c == 'B') {
                printf(" | ____|  \n");
                printf(" | |__   \n");
                printf(" |___ \\ \n");
                printf("  ___) |\n");
                printf(" |____/ \n");
            } else if (c == 'C') {
                printf("   ____   \n");
                printf("  / ___|  \n");
                printf(" | |     \n");
                printf(" | |___  \n");
                printf("  \\____| \n");
            } else if (c == 'D') {
                printf(" |  __ \\  \n");
                printf(" | |  | | \n");
                printf(" | |  | | \n");
                printf(" | |__| | \n");
                printf(" |_____/  \n");
            } else if (c == 'E') {
                printf(" |  ____| \n");
                printf(" | |      \n");
                printf(" | |___   \n");
                printf(" |_____|  \n");
            } else if (c == 'F') {
                printf(" |  ____| \n");
                printf(" | |      \n");
                printf(" | |___   \n");
                printf(" | |      \n");
                printf(" |_|      \n");
            } else if (c == 'G') {
                printf("   _____  \n");
                printf("  / ____| \n");
                printf(" | |      \n");
                printf(" | |___   \n");
                printf("  \\____|  \n");
            } else if (c == 'H') {
                printf(" |  __ \\  \n");
                printf(" | |  | | \n");
                printf(" | |__| | \n");
                printf(" |_____/  \n");
            } else if (c == 'I') {
                printf("  _____   \n");
                printf(" |_   _|  \n");
                printf("   | |    \n");
                printf("  _| |_   \n");
                printf(" |_____|  \n");
            } else if (c == 'J') {
                printf("      _   \n");
                printf("     | |  \n");
                printf("     | |  \n");
                printf("  _  | |  \n");
                printf(" | |_| |  \n");
                printf("  \\___/   \n");
            } else {
                // Generating a placeholder art for other characters
                printf("   O   \n");
                printf("  /|\\  \n");
                printf("  / \\  \n");
            }
            printf("\n\n");
        } else {
            printf("Character '%c' is not printable!\n\n", c);
        }
    }
}

int main() {
    char input[MAX_LEN];

    printf("🎉 Welcome to the Exciting ASCII Art Generator! 🎉\n");
    printf("Enter a string (max %d characters):\n", MAX_LEN - 1);
    fgets(input, MAX_LEN, stdin);

    // Remove newline character from end of the string
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    printf("\n🎨 Transforming your text into ASCII art! 🎨\n");
    print_ascii_art(input);

    printf("Thank you for using the ASCII Art Generator! 😄\n");
    return 0;
}