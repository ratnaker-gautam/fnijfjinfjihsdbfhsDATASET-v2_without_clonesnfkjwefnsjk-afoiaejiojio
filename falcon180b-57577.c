//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100
#define MAX_TEXT_LENGTH 1000

int main() {
    char text[MAX_TEXT_LENGTH];
    printf("Enter the text to convert: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    // Remove trailing newline character
    int len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }

    int width = 0, height = 0;
    for (int i = 0; text[i]!= '\0'; i++) {
        if (text[i] == '\n') {
            height++;
            width = 0;
        } else {
            width++;
        }
    }

    char ascii_art[MAX_WIDTH][MAX_HEIGHT];
    int x = 0, y = 0;
    for (int i = 0; text[i]!= '\0'; i++) {
        if (text[i] == '\n') {
            x = 0;
            y++;
        } else {
            ascii_art[x][y] = text[i];
            x++;
        }
    }

    printf("ASCII art:\n");
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", ascii_art[j][i]);
        }
        printf("\n");
    }

    return 0;
}