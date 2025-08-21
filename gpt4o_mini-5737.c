//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: genius
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100
#define ART_HEIGHT 5

// Define ASCII art representations for uppercase letters and digits
const char *asciiArt[][ART_HEIGHT] = {
    // A-Z
    {"  /\\  ", " /  \\ ", "/____\\", "|    |", "|    |"}, // A
    {"|\\   |", "| \\  |", "|  \\ |", "|   \\|", "|____|"}, // B
    {"  ___ ", " / _ \\ ", "| | | |", "| |_| |", " \\___/ "}, // C
    {"|\\    ", "| \\   ", "|  |  ", "|  |  ", "|__|  "}, // D
    {"|\\    ", "| |   ", "| |__ ", "| |   ", "|____|"}, // E
    {"|\\     ", "| |    ", "| |__  ", "|  __|", "| |   "}, // F
    {"  ___ ", " / _ \\ ", "|  _  |", "| |_| |", " \\___/ "}, // G
    {"|\\    ", "| |\\   ", "| | |  ", "| |  | ", "|____|"}, // H
    {" /\\  ", "/  \\ ", "\\   /", " \\ / ", "  \\  "}, // I
    {"     /\\", "    /  \\", "   /   ", "  /    ", " /____ "}, // J
    {"|\\   |", "| \\  |", "|  \\/ ", "|    |", "|    |"}, // K
    {"|\\    ", "| |   ", "| |   ", "| |   ", "|____|"}, // L
    {"|\\     ", "| \\    ", "|  \\   ", "|   \\  ", "|____| "}, // M
    {"|\\    ", "| \\   ", "|  |  ", "|   | ", "|____|"}, // N
    {"  ___ ", " / _ \\ ", "| | | |", "| |_| |", " \\___/ "}, // O
    {"|\\    ", "| |   ", "| |__ ", "|    |", "|    |"}, // P
    {"  ___ ", " / _ \\ ", "| | | |", "| |_/ |", " \\___/ "}, // Q
    {"|\\    ", "| |   ", "| |__ ", "|    |", "|    |"}, // R
    {"  ___ ", " / _ \\ ", "| | | |", " \\__/ |", " \\___/ "}, // S
    {"|\\    ", "| |   ", "| |   ", "| |   ", "| |___"}, // T
    {"|\\    ", "| \\   ", "|  |  ", "|   | ", "|____|"}, // U
    {"|\\    ", "| \\   ", "|  \\  ", "|   \\ ", "|    \\"}, // V
    {"|\\     ", "| \\    ", "|  \\   ", "|   \\  ", "|____| "}, // W
    {"|\\    ", "| \\   ", "|  |  ", "| /|  |", "|/ |__|"}, // X
    {"|\\    ", "| \\   ", "|  |  ", "|  |  ", "|__|  "}, // Y
    {"|\\    ", "| \\   ", "|  |  ", "|   | ", "|____| "}  // Z
};

// Print the ASCII art of a given character
void printAsciiArt(char c) {
    if (c >= 'A' && c <= 'Z') {
        int index = c - 'A';
        for (int i = 0; i < ART_HEIGHT; i++) {
            printf("%s  ", asciiArt[index][i]);
        }
    } else if (c >= '0' && c <= '9') {
        // ASCII representations for digits can be added here
        printf("Digit representations not implemented yet.\n");
    } else {
        printf("Character not supported: %c\n", c);
    }
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string (uppercase A-Z): ");
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove trailing newline character
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Print ASCII Art for each character in the input string
    for (size_t i = 0; i < strlen(input); i++) {
        printAsciiArt(input[i]);
        printf("\n");
    }

    return 0;
}