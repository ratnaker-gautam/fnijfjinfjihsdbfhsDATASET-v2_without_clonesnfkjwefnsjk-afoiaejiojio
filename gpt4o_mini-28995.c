//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 1000
#define ASCII_ART_WIDTH 80

void print_ascii_art(char *text) {
    int length = strlen(text);
    char line[ASCII_ART_WIDTH + 1];

    // Horizontal separator
    for (int i = 0; i < ASCII_ART_WIDTH; i++) {
        line[i] = '-';
    }
    line[ASCII_ART_WIDTH] = '\0';
    printf("%s\n", line);

    // Centering the text within ASCII art constraints
    int padding = (ASCII_ART_WIDTH - length) / 2;
    if (padding < 0) padding = 0; // Ensure no negative padding

    for (int i = 0; i < padding; i++) {
        putchar(' ');
    }
    printf("%s\n", text);

    // Another horizontal separator
    printf("%s\n", line);
}

void generate_ascii_art(char *text) {
    // Separate each char
    for (int i = 0; i < strlen(text); i++) {
        char c = text[i];
        
        // Different ASCII art representation based on character
        if (c >= 'A' && c <= 'Z') {
            printf("ASCII Art for %c (uppercase)\n", c);
            print_ascii_art("  ___   ");
            print_ascii_art(" / _ \\  ");
            print_ascii_art("/ /_\\ \\ ");
            print_ascii_art("|  _  | ");
            print_ascii_art("|_| |_| ");
        } else if (c >= 'a' && c <= 'z') {
            printf("ASCII Art for %c (lowercase)\n", c);
            print_ascii_art("  _   _   ");
            print_ascii_art(" | | | |  ");
            print_ascii_art(" | | | |_ ");
            print_ascii_art(" | | | __|");
            print_ascii_art(" |_| |_ |");
        } else if (c >= '0' && c <= '9') {
            printf("ASCII Art for %c (digit)\n", c);
            print_ascii_art("  ___  ");
            print_ascii_art(" |   \\ ");
            print_ascii_art(" | |) | ");
            print_ascii_art(" |___/ ");
        } else {
            print_ascii_art("Unknown Character");
        }
    }
}

int main() {
    char text[MAX_STRING_LENGTH];

    printf("Enter text to convert to ASCII Art (max 1000 characters): ");
    fgets(text, sizeof(text), stdin); // Read string from user while allowing for spaces
    text[strcspn(text, "\n")] = 0; // Remove trailing newline

    printf("\nGenerating ASCII Art for: \"%s\"\n\n", text);
    generate_ascii_art(text);

    return 0;
}