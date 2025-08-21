//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 24

typedef struct {
    char *text;
    int width;
    int height;
} ascii_art;

void generate_ascii_art(ascii_art *art) {
    int i, j;
    int max_width = MAX_WIDTH;
    int max_height = MAX_HEIGHT;

    if (art->width > max_width) {
        art->width = max_width;
    }

    if (art->height > max_height) {
        art->height = max_height;
    }

    int text_length = strlen(art->text);
    int rows = (text_length + art->width - 1) / art->width;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < art->width; j++) {
            if (i * art->width + j < text_length) {
                printf("%c", toupper(art->text[i * art->width + j]));
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    ascii_art art;
    art.text = "Hello, World!";
    art.width = 8;
    art.height = 6;

    generate_ascii_art(&art);

    return 0;
}