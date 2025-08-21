//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 128
#define ART_HEIGHT 7
#define ART_WIDTH 5

// Function prototypes
void printASCIIArt(char *text);
void drawCharacterArt(char c);
void delay(int milliseconds);
void welcomeMessage();

char asciiArt[MAX_CHAR][ART_HEIGHT][ART_WIDTH + 1] = {
    {' ', ' ', ' ', ' ', ' '}, // Space
    {' ', ' ', 'O', ' ', ' '}, // ! 
    {'\\', '/', ' ', '/', '\\'}, // A
    {'/', ' ', '\\', ' ', '/'}, // A
    {' ', '/', ' ', '\\', ' '}, // B
    {'+', '---', '+', '---', '+'}, // +
};

void welcomeMessage() {
    printf("**********************************\n");
    printf("********** ASCII Art Magic **********\n");
    printf("Enter your text to see it transformed into art!\n");
    printf("**********************************\n");
}

void delay(int milliseconds) {
    usleep(milliseconds * 1000);
}

void drawCharacterArt(char c) {
    if (c >= MAX_CHAR) {
        c = ' '; // Default to space if out of bounds
    }
    for (int i = 0; i < ART_HEIGHT; i++) {
        printf("%s\n", asciiArt[(int)c][i]);
    }
}

void printASCIIArt(char *text) {
    for (int i = 0; text[i] != '\0'; i++) {
        drawCharacterArt(text[i]);
        delay(500);  // Delay for visual effect
    }
}

int main() {
    char input[256];

    welcomeMessage();
    printf("Enter text: ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    printf("\nHere is your ASCII art:\n\n");
    printASCIIArt(input);

    return 0;
}