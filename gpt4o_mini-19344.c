//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: recursive
#include <stdio.h>
#include <string.h>

// Define the ASCII representation for each character
const char *ascii_art[][8] = {
    // Spaces
    {" ", " ", " ", " ", " ", " ", " ", " "},
    // A
    {"  /\  ", " /  \ ", "/____\\", "|    |", "|    |", "|    |", "      ", "      "},
    // B
    {"|---- ", "|    |", "|---- ", "|    |", "|---- ", "      ", "      ", "      "},
    // C
    {"  ____ ", " / __ \\", "| |    ", "| |    ", " \\____/", "      ", "      ", "      "},
    // D
    {"|---- ", "|    |", "|    |", "|    |", "|---- ", "      ", "      ", "      "},
    // E
    {"|----- ", "|      ", "|----  ", "|      ", "|_____ ", "      ", "      ", "      "},
    // F
    {"|----- ", "|      ", "|----  ", "|      ", "|      ", "      ", "      ", "      "},
    // G
    {"  ____ ", " / __ \\", "|  ___/", "|    |", " \\___|", "      ", "      ", "      "},
    // H
    {"|    |", "|    |", "|---- |", "|    |", "|    |", "      ", "      ", "      "},
    // I
    {"  ___ ", " | | |", " | | |", " | | |", " |_|_|", "      ", "      ", "      "},
    // J
    {"    __", "   |  |", "   |  |", "   |  |", " __|  |", "      ", "      ", "      "},
    // K
    {"|    /", "|   / ", "|--/  ", "|  \\  ", "|   \\ ", "      ", "      ", "      "},
    // L
    {"|     ", "|     ", "|     ", "|     ", "|_____", "      ", "      ", "      "},
    // M
    {"|\\   /|", "| \\ / |", "|  |  |", "|  |  |", "|  |  |", "      ", "      ", "      "},
    // N
    {"|\\   |", "| \\  |", "|  \\ |", "|   \\|", "|    |", "      ", "      ", "      "},
    // O
    {"  ____ ", " |    |", " |    |", " |    |", "  \\__/ ", "      ", "      ", "      "},
    // P
    {"|---- ", "|    |", "|---- ", "|     ", "|     ", "      ", "      ", "      "},
    // Q
    {"  ____ ", " |    |", " |    |", " |  \\ |", "  \\__\\|", "      ", "      ", "      "},
    // R
    {"|---- ", "|    |", "|---- ", "|   \\ ", "|    |", "      ", "      ", "      "},
    // S
    {"  ____ ", " / __ \\", " \\__  \\", "    | |", " \\____/", "      ", "      ", "      "},
    // T
    {"|-----|", "   | | ", "   | | ", "   | | ", "   |_| ", "      ", "      ", "      "},
    // U
    {"|    |", "|    |", "|    |", "|    |", " \\__/ ", "      ", "      ", "      "},
    // V
    {"\\    /", " \\  / ", "  \\/  ", "       ", "       ", "      ", "      ", "      "},
    // W
    {"|\\    /|", "| \\  / |", "|  \\/  |", "|      |", "       ", "      ", "      ", "      "},
    // X
    {"\\    /", " \\  / ", "  \\/  ", " /  \\ ", "/    \\", "      ", "      ", "      "},
    // Y
    {"\\    /", " \\  / ", "  \\/  ", "   |   ", "   |   ", "      ", "      ", "      "},
    // Z
    {"|----- ", "    /  ", "   /   ", "  /    ", "|_____|", "      ", "      ", "      "},
};

// Recursive function to print ASCII art for the string
void print_ascii_art(const char *str, int index) {
    if (str[index] == '\0') { // Base case
        return;
    }
    
    int char_index = (str[index] >= 'A' && str[index] <= 'Z') ? (str[index] - 'A' + 1) :
                     (str[index] >= 'a' && str[index] <= 'z') ? (str[index] - 'a' + 1) : 0;
    
    // Print each line of the ASCII art for the character
    for (int i = 0; i < 8; i++) {
        if (ascii_art[char_index][i][0] != '\0') {
            printf("%s", ascii_art[char_index][i]);
        }
        printf("  "); // Add space between characters
    }
    printf("\n");
    
    // Recursive call for the next character
    print_ascii_art(str, index + 1);
}

int main() {
    char input[256];
    printf("Enter a string (A-Z or a-z): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline from input
    input[strcspn(input, "\n")] = 0;
    
    // Print ASCII art representation
    print_ascii_art(input, 0);

    return 0;
}