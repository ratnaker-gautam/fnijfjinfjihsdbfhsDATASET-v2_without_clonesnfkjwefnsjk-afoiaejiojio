//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100

typedef struct {
    char *data;
    int width;
    int height;
} AsciiArt;

AsciiArt *generate_ascii_art(const char *text) {
    AsciiArt *art = malloc(sizeof(AsciiArt));
    if (!art) {
        fprintf(stderr, "Error: Failed to allocate memory.\n");
        exit(1);
    }

    art->data = malloc((MAX_WIDTH + 1) * (MAX_HEIGHT + 1) * sizeof(char));
    if (!art->data) {
        fprintf(stderr, "Error: Failed to allocate memory.\n");
        free(art);
        exit(1);
    }

    art->width = 0;
    art->height = 0;

    int x = 0, y = 0;
    for (int i = 0; text[i]; i++) {
        if (isalpha(text[i])) {
            art->data[y * (MAX_WIDTH + 1) + x] = text[i];
            x++;
        } else if (text[i] == '\n') {
            x = 0;
            y++;
        }

        if (x >= MAX_WIDTH) {
            x = 0;
            y++;
        }

        if (y >= MAX_HEIGHT) {
            break;
        }
    }

    art->width = x;
    art->height = y;

    return art;
}

void print_ascii_art(const AsciiArt *art) {
    for (int y = 0; y < art->height; y++) {
        for (int x = 0; x < art->width; x++) {
            printf("%c", art->data[y * (MAX_WIDTH + 1) + x]);
        }
        printf("\n");
    }
}

int main() {
    AsciiArt *art = generate_ascii_art("Hello, world!");
    print_ascii_art(art);

    free(art->data);
    free(art);

    return 0;
}