//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25
#define MAX_LINES 1000

typedef struct {
    char *text;
    int width;
    int height;
    int lines;
} AsciiArt;

AsciiArt createArt(char *text) {
    int width = 0, height = 0, lines = 0;
    char *line = strtok(text, "\n");
    while (line!= NULL) {
        int len = strlen(line);
        if (len > width) {
            width = len;
        }
        height++;
        lines++;
        line = strtok(NULL, "\n");
    }
    AsciiArt art = {text, width, height, lines};
    return art;
}

void printArt(AsciiArt art) {
    int i, j;
    for (i = 0; i < art.lines; i++) {
        char *line = strtok(art.text, "\n");
        int len = strlen(line);
        for (j = 0; j < len; j++) {
            printf("%c", line[j]);
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_LINES];
    printf("Enter your text:\n");
    fgets(input, MAX_LINES, stdin);

    AsciiArt art = createArt(input);
    printf("Width: %d\nHeight: %d\nLines: %d\n", art.width, art.height, art.lines);

    printf("\n");
    printArt(art);

    return 0;
}