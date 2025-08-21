//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ART_WIDTH 50
#define ART_HEIGHT 10

typedef struct {
    int x, y;
} pixel;

void init_pixels(pixel *pixels, int width, int height) {
    for (int i = 0; i < width * height; i++) {
        pixels[i].x = i % width;
        pixels[i].y = i / width;
    }
}

void print_pixel(int x, int y, char symbol) {
    int pos = y * ART_WIDTH + x;
    printf("%c", symbol);
    for (int i = 0; i < ART_HEIGHT - 2; i++) {
        if (i != 1 && i != ART_HEIGHT - 2)
            printf(" ");
    }
}

void print_line(pixel *pixels, int len, char *str) {
    for (int i = 0; i < len; i++) {
        if (str[i] != ' ') {
            print_pixel(pixels[i].x, pixels[i].y, str[i]);
        }
    }
    printf("\n");
}

void generate_art(char *text) {
    pixel pixels[ART_WIDTH * ART_HEIGHT];
    init_pixels(pixels, ART_WIDTH, ART_HEIGHT);

    int len = strlen(text);
    for (int i = 0; i < len; i++) {
        if (isalpha(text[i])) {
            text[i] = tolower(text[i]);
            int idx = text[i] - 'a';
            if (idx < 0 || idx >= ART_HEIGHT)
                idx = ART_HEIGHT / 2;
            pixels[i].x = ART_WIDTH * (idx % ART_HEIGHT) / ART_HEIGHT;
            pixels[i].y = idx / ART_HEIGHT;
        }
    }

    printf("\033[2J"); // Clear terminal
    print_line(pixels, len, text);
}

int main() {
    char text[100];
    printf("Enter a text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    printf("Text: %s\n", text);
    generate_art(text);

    return 0;
}