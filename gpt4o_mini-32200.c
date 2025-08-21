//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25

void initializeCanvas(char canvas[MAX_HEIGHT][MAX_WIDTH]) {
    for (int i = 0; i < MAX_HEIGHT; i++) {
        for (int j = 0; j < MAX_WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

void drawChar(char canvas[MAX_HEIGHT][MAX_WIDTH], char ch, int x, int y) {
    if (x < MAX_WIDTH && y < MAX_HEIGHT) {
        canvas[y][x] = ch;
    }
}

void displayCanvas(char canvas[MAX_HEIGHT][MAX_WIDTH]) {
    for (int i = 0; i < MAX_HEIGHT; i++) {
        for (int j = 0; j < MAX_WIDTH; j++) {
            putchar(canvas[i][j]);
        }
        putchar('\n');
    }
}

void convertToASCIIArt(const char *input, char canvas[MAX_HEIGHT][MAX_WIDTH]) {
    const char *asciiArt[] = {
        "  ##  ",
        " #  # ",
        "#    #",
        "######",
        "#    #",
        "#    #",
        "#    #"
    };

    int len = strlen(input);
    int x = 0;

    for (int i = 0; i < len; i++) {
        char ch = input[i];
        // Check if character is a space, if so treat distinctively
        if (ch == ' ') {
            x += 6;  // increment for space width
            continue;
        }
        if (ch < 'A' || ch > 'G') {
            // Only supporting A-G for demonstration
            continue;
        }

        int index = ch - 'A';
        
        // Copy ASCII representation to canvas
        for (int row = 0; row < 7; row++) {
            if (x + 5 < MAX_WIDTH && (row < MAX_HEIGHT)) {
                for (int col = 0; col < 6; col++) {
                    if (asciiArt[row][col] == '#' && (col + x < MAX_WIDTH))
                        drawChar(canvas, '#', x + col, row);
                }
            }
        }
        x += 7;  // Move for next character
    }
}

int main() {
    char canvas[MAX_HEIGHT][MAX_WIDTH];
    initializeCanvas(canvas);

    char input[100];

    printf("Enter your text (A-G): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;  // Remove newline character

    convertToASCIIArt(input, canvas);
    
    printf("\nASCII Art Output:\n\n");
    displayCanvas(canvas);

    return 0;
}