//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 40

typedef struct {
    char *data;
    int width;
    int height;
} ascii_art;

ascii_art *generate_ascii_art(char *text) {
    int text_width = strlen(text);
    int text_height = 1;
    int i, j;
    ascii_art *result = malloc(sizeof(ascii_art));
    result->data = malloc(text_width * text_height * sizeof(char));
    result->width = text_width;
    result->height = text_height;

    for (i = 0; i < text_height; i++) {
        for (j = 0; j < text_width; j++) {
            if (text[j]!= '\n') {
                result->data[i * text_width + j] = text[j];
            } else {
                text_height++;
                text_width = j;
                break;
            }
        }
    }

    return result;
}

void print_ascii_art(ascii_art *art) {
    int i, j;
    for (i = 0; i < art->height; i++) {
        for (j = 0; j < art->width; j++) {
            printf("%c", art->data[i * art->width + j]);
        }
        printf("\n");
    }
}

int main() {
    char text[] = "Hello, world!\n";
    ascii_art *art = generate_ascii_art(text);
    print_ascii_art(art);
    free(art->data);
    free(art);
    return 0;
}