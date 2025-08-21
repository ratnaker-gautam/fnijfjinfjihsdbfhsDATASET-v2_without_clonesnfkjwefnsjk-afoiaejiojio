//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25

typedef struct {
    char *text;
    int width;
    int height;
} TextArt;

void generate_ascii_art(TextArt *art) {
    int i, j, k;
    int text_width = strlen(art->text);
    int text_height = strlen(art->text) / art->width;

    for (i = 0; i < art->height; i++) {
        for (j = 0; j < art->width; j++) {
            if ((i * art->width + j) < text_width) {
                printf(" ");
            } else if ((i * art->width + j) < text_height * art->width) {
                printf("-");
            } else {
                printf("+");
            }
        }
        printf("\n");
    }

    for (i = 0; i < text_height; i++) {
        for (j = 0; j < art->width; j++) {
            if ((i * art->width + j) < text_width) {
                printf(" ");
            } else if ((i * art->width + j) < text_height * art->width) {
                printf("-");
            } else {
                printf("+");
            }
        }
        printf("\n");
    }
}

int main() {
    TextArt art = {
       .text = "Hello, World!",
       .width = 10,
       .height = 5
    };

    generate_ascii_art(&art);

    return 0;
}