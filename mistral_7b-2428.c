//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define HEIGHT 5
#define WIDTH 10
#define MAX_CHAR 128
#define MAX_LEN 100

char *asciiArt[HEIGHT][WIDTH];
char text[MAX_LEN];

void initArt() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            asciiArt[i][j] = (i * WIDTH + j < MAX_CHAR) ? (char)i * WIDTH + j : ' ';
        }
    }
}

void printArt() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++)
            printf("%c", asciiArt[i][j]);
        printf("\n");
    }
}

int main() {
    initArt();
    printf("Enter text: ");
    fgets(text, MAX_LEN, stdin);
    text[strcspn(text, "\n")] = '\0';

    printf("\nASCII ART:\n");
    printArt();

    int len = strlen(text);
    int i, j, k;

    for (i = 0; i < HEIGHT && i < len; i++) {
        for (j = 0; j < WIDTH; j++) {
            k = text[i] - 97;
            if (asciiArt[i][j] != ' ') {
                if (k >= 0 && k < 26)
                    asciiArt[i][j] = (char)(asciiArt[i][j] + k - 'a' + 32);
                else
                    asciiArt[i][j] = ' ';
            }
        }
    }

    printf("\nModified ASCII ART:\n");
    printArt();

    return 0;
}