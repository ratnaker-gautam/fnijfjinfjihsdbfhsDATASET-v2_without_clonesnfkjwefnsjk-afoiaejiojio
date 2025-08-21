//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 24
#define MAX_CHARS_PER_LINE (MAX_WIDTH / 3)

typedef struct {
    int x, y;
} Point;

typedef struct {
    char *text;
    int width, height;
    Point *points;
} TextArt;

void generate_ascii_art(const char *input_text, TextArt *output_art) {
    int num_chars = strlen(input_text);
    int num_lines = (num_chars + MAX_CHARS_PER_LINE - 1) / MAX_CHARS_PER_LINE;

    output_art->width = num_lines * 3;
    output_art->height = num_lines;
    output_art->text = strdup(input_text);
    output_art->points = calloc(num_chars, sizeof(Point));

    int line_num = 0;
    int char_num = 0;

    for (int i = 0; i < num_chars; i++) {
        if (isspace(input_text[i])) {
            line_num++;
            char_num = 0;
        } else {
            output_art->points[i].x = (line_num % 2) * 3 + (char_num % 3);
            output_art->points[i].y = line_num / 2;
            char_num++;
        }
    }
}

void print_ascii_art(const TextArt *art) {
    for (int i = 0; i < art->height; i++) {
        for (int j = 0; j < art->width; j++) {
            if (art->points[i * art->width + j].x >= 0 && art->points[i * art->width + j].y >= 0) {
                printf("%c", art->text[art->points[i * art->width + j].y * MAX_CHARS_PER_LINE + art->points[i * art->width + j].x]);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    char *input_text = "Hello, world!";
    TextArt art;

    generate_ascii_art(input_text, &art);
    print_ascii_art(&art);

    free(art.text);
    free(art.points);

    return 0;
}