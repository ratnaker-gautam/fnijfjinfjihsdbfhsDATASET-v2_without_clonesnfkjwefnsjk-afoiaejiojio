//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_CHARS 1000

typedef struct {
    char ch;
    int x;
    int y;
    int c;
} pixel;

pixel *text;
char *input;
int input_len;
int text_len;

void init() {
    text = malloc(MAX_CHARS * sizeof(pixel));
    input = malloc(MAX_CHARS * sizeof(char));
    input_len = 0;
    text_len = 0;
}

void add_char(char ch) {
    if (text_len >= MAX_CHARS) {
        printf("Error: Input too long.\n");
        exit(1);
    }
    pixel p;
    p.ch = ch;
    p.x = (int)round((double)WIDTH / 2 - (double)text_len / 2);
    p.y = HEIGHT - 1;
    p.c = 0;
    strncat(input, &ch, 1);
    input_len++;
    text[text_len++] = p;
}

void render() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            putchar(' ');
        }
        putchar('\n');
    }
    for (i = 0; i < text_len; i++) {
        pixel p = text[i];
        int c = p.c;
        while (c < 8) {
            int x = p.x + c * 8 - 1;
            int y = p.y - 8 + i;
            if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
                putchar(p.ch);
            }
            c++;
        }
    }
}

int main() {
    init();
    char *input_str = "Minimalist C Text to ASCII Art Generator Example Program";
    int i;
    for (i = 0; i < strlen(input_str); i++) {
        add_char(tolower(input_str[i]));
    }
    render();
    return 0;
}