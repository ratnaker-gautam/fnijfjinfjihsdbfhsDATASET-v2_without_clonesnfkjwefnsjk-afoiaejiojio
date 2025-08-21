//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25
#define WHITE "\x1B[37m"
#define BLACK "\x1B[30m"
#define RESET "\x1B[0m"

typedef struct {
    char *text;
    int width;
    int height;
} TextArt;

TextArt *create_text_art(char *text) {
    int len = strlen(text);
    int width = (len + MAX_WIDTH - 1) / MAX_WIDTH;
    int height = (width + MAX_HEIGHT - 1) / MAX_HEIGHT;
    TextArt *art = malloc(sizeof(TextArt));
    art->text = strdup(text);
    art->width = width;
    art->height = height;
    return art;
}

void print_text_art(TextArt *art, int x, int y) {
    for (int i = 0; i < art->height; i++) {
        for (int j = 0; j < art->width; j++) {
            char c = art->text[i * art->width + j];
            if (isprint(c)) {
                printf("%s%c", (i == 0 || j == 0)? BLACK : WHITE, c);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void destroy_text_art(TextArt *art) {
    free(art->text);
    free(art);
}

int main() {
    char *text = "Hello, world!";
    TextArt *art = create_text_art(text);
    int x = (MAX_WIDTH - art->width) / 2;
    int y = (MAX_HEIGHT - art->height) / 2;
    print_text_art(art, x, y);
    destroy_text_art(art);
    return 0;
}