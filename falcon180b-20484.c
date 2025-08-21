//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25
#define NUM_COLORS 8

typedef struct {
    int x, y;
    char ch;
    int color;
} TextChar;

void print_text_char(TextChar tc) {
    printf("\033[38;5;%dm%c\033[0m", tc.color + 30, tc.ch);
}

void print_text(const char* text, int x, int y, int color) {
    int len = strlen(text);
    for (int i = 0; i < len; i++) {
        TextChar tc = {.x = x + i,.y = y,.ch = text[i],.color = color};
        print_text_char(tc);
    }
}

void draw_text(const char* text, int x, int y, int color) {
    for (int i = 0; i < strlen(text); i++) {
        if (text[i] == '\n') {
            y += 10; // Increase y by 10 to add some space between lines
            x = 0;
        } else {
            TextChar tc = {.x = x,.y = y,.ch = text[i],.color = color};
            print_text_char(tc);
            x += 8; // Each character is 8 pixels wide
        }
    }
}

void generate_ascii_art(const char* text) {
    int max_width = strlen(text) * 8;
    if (max_width > MAX_WIDTH) {
        printf("Error: Text is too wide.\n");
        exit(1);
    }

    int max_height = (strlen(text) * 10) / MAX_WIDTH;
    if (max_height > MAX_HEIGHT) {
        printf("Error: Text is too tall.\n");
        exit(1);
    }

    int num_colors = rand() % NUM_COLORS + 1;
    int colors[NUM_COLORS] = {0};
    for (int i = 0; i < num_colors; i++) {
        colors[i] = rand() % 8 + 30;
    }

    for (int i = 0; i < num_colors; i++) {
        draw_text(text, (MAX_WIDTH - strlen(text) * 8) / 2, (MAX_HEIGHT - 10) / 2 + i * 10, colors[i]);
    }
}

int main() {
    const char* text = "Hello, world!";
    generate_ascii_art(text);
    return 0;
}