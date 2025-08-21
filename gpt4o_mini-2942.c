//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert a character to ASCII art
void charToAsciiArt(char c, char *asciiArt) {
    // Define ASCII art for characters A-Z, a-z, and 0-9
    char *asciiArtMap[62][5] = {
        {"  __   ", " / _|  ", "| |_   ", "|  _|  ", "|_|    "}, // A
        {" __   ", "|  |  ", "|--|  ", "|  |  ", "|__|  "}, // B
        {" __    ", "|  |   ", "|  |   ", "|  |   ", "|__|   "}, // C
        {" __   ", "|  |  ", "|  |  ", "|  |  ", "|__|  "}, // D
        {" ____  ", "|___  |", "   / / ", "  / /  ", " /_/   "}, // E
        {" ____  ", "|___  |", "   / / ", "  / /  ", " /_/   "}, // F
        {"  __   ", " /  |  ", "|   |  ", "|  _|  ", "|_|    "}, // G
        {" __    ", "|  |   ", "|--|   ", "|  |   ", "|  |   "}, // H
        {" ____  ", "|  |  |", "|__|__|", "|______|", "       "}, // I
        {" __    ", "|  |   ", "|  |   ", "|__|   ", "|____  "}, // J
        {" _\\    ", "|  |   ", "|--|   ", "|  |   ", "|  |   "}, // K
        {" ___   ", "|      ", "|      ", "|      ", "|_____ "}, // L
        {"     _  ", "  | |  ", "  | |  ", "  | |  ", "_| |_|_"}, // M
        {"     _  ", "  | |  ", "  | |  ", "  | |  ", "__| |__|"}, // N
        {" __    ", "|  |   ", "|  |   ", "|  |   ", "|__|   "}, // O
        {" ____  ", "|___|  ", "|--|   ", "|      ", "|      "}, // P
        {" __    ", "|  |   ", "|  |   ", "| | |  ", "|__|   "}, // Q
        {" ____  ", "|___|  ", "|--|   ", "|  |   ", "|  |   "}, // R
        {" __    ", "|__|   ", "|      ", "|  |   ", "|__|   "}, // S
        {"____   ", "|   |  ", "|   |  ", "|   |  ", "|___|  "}, // T
        {" __    ", "|  |   ", "|  |   ", "|  |   ", "|__|   "}, // U
        {"__  __  ", "| |/ /  ", "|_/ /   ", "| | |   ", "|_|_|   "}, // V
        {"    _   ", "   | |  ", "   | |  ", "___|_|  ", "| |  |  "}, // W
        {" __   ", "|  |  ", "|--|  ", "|  |  ", "|__|  "}, // X
        {"__  __  ", "|  | | ", "|  | | ", "|  | | ", "|__|  "}, // Y
        {"_____  ", "    /  ", "   /   ", "  /    ", " /     "}, // Z
        {"  _  ", " | | ", " | | ", " |_| ", "     "}, // 0
        {"  _  ", " | | ", " |_| ", " | | ", " | | "}, // 1
        {"  _  ", " |_| ", " |  |", " |_| ", "     "}, // 2
        {"  _  ", " |_| ", "  | |", " |_| ", "     "}, // 3
        {"     _  ", " |  | |  ", " |_| |__ ", "      |   ", "   __|    "}, // 4
        {"  _  ", " |__|", "  | |", " |_|  ", "       "}, // 5
        {"  _  ", " |__|", " |_| ", " | | ", " |_| "}, // 6
        {"____   ", "|  |  ", "| | |  ", "| | |  ", "|    "}, // 7
        {"  _  ", " | |", " |_| ", "     ", "     "}, // 8
        {"  _  ", " |_|", "     ", "  | |", " |_| "}, // 9
    };

    // Handle characters A-Z and a-z
    if (c >= 'A' && c <= 'Z') {
        strcpy(asciiArt, asciiArtMap[c - 'A']);
    } else if (c >= 'a' && c <= 'z') {
        strcpy(asciiArt, asciiArtMap[c - 'a' + 26]);
    } 
    // Handle characters 0-9
    else if (c >= '0' && c <= '9') {
        strcpy(asciiArt, asciiArtMap[c - '0' + 52]);
    } else {
        // If not a supported character
        strcpy(asciiArt, "     ");
    }
}

// Function to create ASCII art of a string
void stringToAsciiArt(const char *text) {
    char asciiArt[5][8];
    int length = strlen(text);
    
    // Initialize the output array to store the ASCII art lines
    char output[5][length * 8 + 1]; // 8 characters wide for each char +1 for null terminator
    for (int i = 0; i < 5; i++) {
        output[i][0] = '\0'; // Initialize each output line
    }

    // Convert each character in the string to ASCII art
    for (int j = 0; j < length; j++) {
        char currentChar = text[j];
        char asciiChar[8];

        charToAsciiArt(currentChar, asciiChar);

        // Append each line of the ASCII art to the corresponding line in output
        for (int i = 0; i < 5; i++) {
            strcat(output[i], asciiChar[i]);
        }
        for (int i = 0; i < 5; i++) {
            strcat(output[i], " "); // Add space between characters
        }
    }

    // Print the final ASCII Art
    for (int i = 0; i < 5; i++) {
        printf("%s\n", output[i]);
    }
}

int main() {
    char text[100]; // Buffer to hold input text
    
    // Ask the user for input
    printf("Enter text to convert to ASCII Art: ");
    fgets(text, sizeof(text), stdin);
    
    // Remove newline character from fgets
    text[strcspn(text, "\n")] = 0;

    // Generate ASCII art
    stringToAsciiArt(text);
    
    return 0;
}