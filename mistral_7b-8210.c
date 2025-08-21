//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 40
#define HEIGHT 10

char art[HEIGHT][WIDTH];

void initArt() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            art[i][j] = ' ';
        }
    }
}

void printArt() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            putchar(art[i][j]);
        }
        putchar('\n');
    }
}

void convertTextToArt(const char* text) {
    int len = strlen(text);
    int i, j, asciiValue;

    for (i = 0; i < len; i++) {
        asciiValue = tolower((unsigned char)text[i]);
        j = asciiValue % WIDTH;

        if (asciiValue >= 32 && asciiValue <= 126) {
            art[(asciiValue - 32) / 16][j] = text[i];
        }
    }
}

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("Usage: %s <text_file>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    char buffer[1024];
    char* line = NULL;
    size_t len = 0;
    ssize_t read;

    initArt();

    while ((read = getline(&line, &len, file)) != -1) {
        convertTextToArt(line);
        free(line);
    }

    fclose(file);
    free(line);

    printArt();

    return 0;
}