//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 100
#define MAX_ASCII_HEIGHT 5

const char ascii_map[26][MAX_ASCII_HEIGHT][6] = {
    // A-Z
    {"  /\  ", " /  \ ", "/____\\", "|    |", "|    |"},
    {"|==|  ", "|  |  ", "|  |  ", "|==|  ", "|    |"},
    {"|==|  ", "|      ", "|==|  ", "|  |  ", "|==|  "},
    {"|==|  ", "|  |  ", "|  |  ", "|==|  ", "|    |"},
    {"|====|", "|  |  ", "|====|", "|    |", "|    |"},
    {" |==  ", "|==|  ", "|==|  ", "|  |  ", "|    |"},
    {"  __  ", " |==| ", " |==| ", " |  | ", " |__| "},
    {" /\\  ", "/  \\ ", "|==| ", "|  | ", "|__| "},
    {"|==|  ", "|==|  ", "|==|  ", "|  |  ", "|__|  "},
    {"|==|  ", "|==|  ", "|  |  ", "|  |  ", "|__|  "},
    {"|  |  ", "|==|  ", "|==|  ", "|  |  ", "|    |"},
    {"|__|  ", "|==|  ", "|  |  ", "|  |  ", "|__|  "},
    {"|===| ", "|===| ", "|===| ", "|   | ", "|   | "},
    {"|===| ", "|==|  ", "|===| ", "|  |  ", "|__|  "},
    {"  /\\  ", " /  \\ ", "/____\\", "|    |", "|    |"},
    {"|==|  ", "|  |  ", "|==|  ", "|  |  ", "|    |"},
    {"|==|  ", "|==|  ", "|==|  ", "|  |  ", "|__|  "},
    {"|  |  ", "|==|  ", "|  |  ", "|  |  ", "|__|  "},
    {"|==|  ", "|==|  ", "|==|  ", "|  |  ", "|    |"},
    {"|__|  ", "|==|  ", "|==|  ", "|  |  ", "|__|  "},
    {"  /\\  ", " /__\\ ", " |==| ", " |  | ", " |__| "},
    {"  __  ", " |==| ", " |==| ", " |  | ", " |__| "},
    {"|==|  ", "|  |  ", "|  |  ", "|==|  ", "|    |"},
    {"|__|  ", "|==|  ", "|==|  ", "|  |  ", "|__|  "},
    {"  __  ", " |==| ", " |==| ", " |  | ", " |__| "},
    {"|    |", "|    |", "|====|", "|    |", "|    |"}
};

// Function to convert character to ASCII art
void print_ascii_char(char c) {
    if (c >= 'A' && c <= 'Z') {
        for (int i = 0; i < MAX_ASCII_HEIGHT; i++) {
            printf("%s", ascii_map[c - 'A'][i]);
            if (i < MAX_ASCII_HEIGHT - 1) {
                printf("\n");
            }
        }
    } else if (c == ' ') {
        for (int i = 0; i < MAX_ASCII_HEIGHT; i++) {
            printf("      ");
            if (i < MAX_ASCII_HEIGHT - 1) {
                printf("\n");
            }
        }
    }
}

// Function to print the ASCII art for the entire text
void print_ascii_art(const char* text) {
    for (int i = 0; i < MAX_ASCII_HEIGHT; i++) {
        for (const char* ptr = text; *ptr != '\0'; ptr++) {
            if (*ptr >= 'A' && *ptr <= 'Z') {
                printf("%s", ascii_map[*ptr - 'A'][i]);
            } else if (*ptr == ' ') {
                printf("      ");
            }
            printf("  "); // Spacing between characters
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Enter a text (uppercase A-Z): ");
    fgets(input, sizeof(input), stdin);
    strtok(input, "\n"); // Remove newline character

    // Check for valid input
    for (int i = 0; input[i] != '\0'; i++) {
        if (!((input[i] >= 'A' && input[i] <= 'Z') || input[i] == ' ')) {
            printf("Invalid character detected! Please use uppercase letters A-Z and spaces only.\n");
            return 1;
        }
    }

    printf("\nASCII Art Representation:\n");
    print_ascii_art(input);

    return 0;
}