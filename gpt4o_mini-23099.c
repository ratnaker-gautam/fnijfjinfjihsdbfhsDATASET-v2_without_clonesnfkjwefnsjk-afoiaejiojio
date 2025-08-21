//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: mathematical
#include <stdio.h>
#include <string.h>

#define HEIGHT 5
#define WIDTH 3
#define SPACE ' '

void printChar(char c);
void printMatrix(char matrix[HEIGHT][WIDTH]);
int getASCIIValue(char c);
void generateASCIIArt(char *text);

int main() {
    char text[100];
    printf("Enter text to convert into ASCII art: ");
    fgets(text, sizeof(text), stdin);

    // Remove the newline character if it exists
    text[strcspn(text, "\n")] = 0;

    printf("\nHere is the ASCII art representation:\n");
    generateASCIIArt(text);
    
    return 0;
}

void generateASCIIArt(char *text) {
    for (int i = 0; i < strlen(text); i++) {
        char c = text[i];
        printChar(c);
        printf("   "); // Adds spacing between characters
    }
    printf("\n\n");
}

void printChar(char c) {
    int asciiValue = getASCIIValue(c);
    char matrix[HEIGHT][WIDTH];

    // Fill matrix with ASCII value representations
    for (int row = 0; row < HEIGHT; row++) {
        for (int col = 0; col < WIDTH; col++) {
            if (row * WIDTH + col < asciiValue) {
                matrix[row][col] = '*';
            } else {
                matrix[row][col] = SPACE;
            }
        }
    }

    printMatrix(matrix);
}

void printMatrix(char matrix[HEIGHT][WIDTH]) {
    for (int row = 0; row < HEIGHT; row++) {
        for (int col = 0; col < WIDTH; col++) {
            printf("%c ", matrix[row][col]);
        }
        printf("\n");
    }
}

int getASCIIValue(char c) {
    if (c >= 32 && c <= 126) {
        return (int)c; // Return ASCII value for printable chars
    }
    return 0; // Non-printable characters will not be represented
}