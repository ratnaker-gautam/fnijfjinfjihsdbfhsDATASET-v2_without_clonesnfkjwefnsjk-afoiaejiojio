//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: ephemeral
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void printAsciiLine(char c, int line);
void printAsciiArt(char *text);

// ASCII art representations for letters and digits
const char *asciiArt[128][5] = {
    ['A'] = {"  /\\" , " /__\\" , "/    \\" , "        " , "        "},
    ['B'] = {"|\"\"|" , "|__|" , "|__ \\" , "        " , "        "},
    ['C'] = {"  __ " , " /  \\" , "|    |" , " \\__/ " , "        "},
    ['D'] = {"|\"\"| " , "|  | " , "|__| " , "        " , "        "},
    ['E'] = {"|\"\"|" , "|___" , "|__ \\" , "        " , "        "},
    ['F'] = {"|\"\"|" , "|___" , "|    " , "        " , "        "},
    ['G'] = {"  __ " , " /  \\" , "| (__) " , " \\__  \\" , "        "},
    ['H'] = {"|\"\"|" , "|__|" , "|  |" , "        " , "        "},
    ['I'] = {"|_  _|" , "  ||  " , "  ||  " , "        " , "        "},
    ['J'] = {"   |_ " , "    |" , "|___|" , "        " , "        "},
    ['K'] = {"|\"\"| ", "|--| " , "|__| " , "        " , "        "},
    ['L'] = {"|    " , "|    " , "|____| " , "        " , "        "},
    ['M'] = {"|\\   /|" , "| \\_/ |" , "|     |" , "        " , "        "},
    ['N'] = {"|\\   |" , "| \\  |" , "|  \\ |" , "        " , "        "},
    ['O'] = {"  __ " , " /  \\" , "|    |" , " \\__/" , "        "},
    ['P'] = {"|\"\"|" , "|__|" , "|    " , "        " , "        "},
    ['Q'] = {"  __ " , " /  \\" , "|    |" , " \\__/\\" , "  \\/\\ "},
    ['R'] = {"|\"\"|" , "|__|" , "|  \\" , "        " , "        "},
    ['S'] = {"  __ " , " /  \\" , " \\__ \\" , "       " , "        "},
    ['T'] = {"|\"\"|" , "  ||  " , "  ||  " , "        " , "        "},
    ['U'] = {"|    |" , "|    |" , "|____|" , "        " , "        "},
    ['V'] = {"\\    /" , " \\  /" , "  \\/" , "        " , "        "},
    ['W'] = {"|     |" , "|  |  |" , "|__|__|" , "        " , "        "},
    ['X'] = {"\\   /" , " \\ /" , "  |" , "        " , "        "},
    ['Y'] = {"\\   /" , " \\ /" , "  |" , "        " , "        "},
    ['Z'] = {"|____|" , "  |  " , " |__|" , "        " , "        "},
    ['0'] = {"  __ " , " |  | " , " |__|" , "        " , "        "},
    ['1'] = {"  |" , "  |" , "  |" , "        " , "        "},
    ['2'] = {" __ " , "  |" , " |__" , "        " , "        "},
    ['3'] = {" __ " , "  |" , " __|" , "        " , "        "},
    ['4'] = {"  |" , "  |" , " __|" , "        " , "        "},
    ['5'] = {" __ " , " |__" , " __|" , "        " , "        "},
    ['6'] = {" __ " , "|__" , "|__|" , "        " , "        "},
    ['7'] = {" __ " , "  |" , "  |" , "        " , "        "},
    ['8'] = {" __ " , "|__|" , "|__|" , "        " , "        "},
    ['9'] = {" __ " , "|__|" , " __|" , "        " , "        "},
    [' '] = {"        " , "        " , "        " , "        " , "        "}
};

// Function to print the ASCII character art for a specific line
void printAsciiLine(char c, int line) {
    if (c < 0 || c > 127 || !asciiArt[c][0]) {
        return; // Ignore characters that are not in the ASCII table
    }
    printf("%s", asciiArt[c][line]);
}

// Function to print ASCII art for the entire text
void printAsciiArt(char *text) {
    int len = strlen(text);
    
    for (int line = 0; line < 5; line++) {
        for (int i = 0; i < len; i++) {
            printAsciiLine(text[i], line);
            printf("  "); // Adding space between characters
        }
        printf("\n");
    }
}

int main() {
    char input[100];

    printf("Welcome to Text to ASCII Art Generator!\n");
    printf("Enter the text to convert (max 99 characters): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input if it exists
    input[strcspn(input, "\n")] = 0;

    printf("Here is your ASCII Art:\n");
    printAsciiArt(input);

    return 0;
}