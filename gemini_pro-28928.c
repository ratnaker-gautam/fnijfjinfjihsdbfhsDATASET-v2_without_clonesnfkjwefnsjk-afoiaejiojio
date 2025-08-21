//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25

typedef struct {
    int width;
    int height;
    char **data;
} AsciiArt;

AsciiArt *asciiArtCreate(int width, int height) {
    AsciiArt *asciiArt = malloc(sizeof(AsciiArt));
    if (asciiArt == NULL) {
        return NULL;
    }

    asciiArt->width = width;
    asciiArt->height = height;
    asciiArt->data = malloc(sizeof(char *) * height);
    if (asciiArt->data == NULL) {
        free(asciiArt);
        return NULL;
    }

    for (int i = 0; i < height; i++) {
        asciiArt->data[i] = malloc(sizeof(char) * (width + 1));
        if (asciiArt->data[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(asciiArt->data[j]);
            }
            free(asciiArt->data);
            free(asciiArt);
            return NULL;
        }
    }

    return asciiArt;
}

void asciiArtDestroy(AsciiArt *asciiArt) {
    for (int i = 0; i < asciiArt->height; i++) {
        free(asciiArt->data[i]);
    }
    free(asciiArt->data);
    free(asciiArt);
}

int asciiArtSetPixel(AsciiArt *asciiArt, int x, int y, char c) {
    if (x < 0 || x >= asciiArt->width || y < 0 || y >= asciiArt->height) {
        return -1;
    }

    asciiArt->data[y][x] = c;
    return 0;
}

int asciiArtGetPixel(AsciiArt *asciiArt, int x, int y) {
    if (x < 0 || x >= asciiArt->width || y < 0 || y >= asciiArt->height) {
        return -1;
    }

    return asciiArt->data[y][x];
}

void asciiArtPrint(AsciiArt *asciiArt) {
    for (int i = 0; i < asciiArt->height; i++) {
        printf("%s\n", asciiArt->data[i]);
    }
}

int main() {
    AsciiArt *asciiArt = asciiArtCreate(MAX_WIDTH, MAX_HEIGHT);
    if (asciiArt == NULL) {
        return 1;
    }

    // Draw a simple ASCII art heart

    for (int y = 0; y < asciiArt->height; y++) {
        for (int x = 0; x < asciiArt->width; x++) {
            if ((x - asciiArt->width / 2) * (x - asciiArt->width / 2) + (y - asciiArt->height / 2) * (y - asciiArt->height / 2) <= asciiArt->width * asciiArt->height / 4) {
                asciiArtSetPixel(asciiArt, x, y, '*');
            }
        }
    }

    asciiArtPrint(asciiArt);

    asciiArtDestroy(asciiArt);

    return 0;
}