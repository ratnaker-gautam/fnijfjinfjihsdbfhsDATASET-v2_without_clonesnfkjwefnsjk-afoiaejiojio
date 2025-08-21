//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25

typedef struct {
    char *data;
    int width;
    int height;
} AsciiArt;

AsciiArt *generate_ascii_art(const char *text) {
    int text_width = strlen(text);
    int text_height = 1;
    AsciiArt *ascii_art = malloc(sizeof(AsciiArt));
    ascii_art->data = malloc(text_width * text_height * sizeof(char));
    ascii_art->width = text_width;
    ascii_art->height = text_height;

    int i, j;
    for (i = 0; i < text_height; i++) {
        for (j = 0; j < text_width; j++) {
            if (text[j] == '\n') {
                ascii_art->data[i * text_width + j] = '\n';
            } else {
                ascii_art->data[i * text_width + j] = text[j];
            }
        }
    }

    return ascii_art;
}

void print_ascii_art(const AsciiArt *ascii_art) {
    int i, j;
    for (i = 0; i < ascii_art->height; i++) {
        for (j = 0; j < ascii_art->width; j++) {
            printf("%c", ascii_art->data[i * ascii_art->width + j]);
        }
        printf("\n");
    }
}

int main() {
    AsciiArt *ascii_art = generate_ascii_art("Hello, world!");
    print_ascii_art(ascii_art);
    free(ascii_art->data);
    free(ascii_art);
    return 0;
}