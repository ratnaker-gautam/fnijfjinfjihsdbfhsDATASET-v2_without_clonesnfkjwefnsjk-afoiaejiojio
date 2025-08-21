//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 80
#define HEIGHT 20

typedef struct {
    char *text;
    int font_size;
    int bold;
    int italic;
    int underline;
} Text;

void draw_text(Text *t, int x, int y) {
    int i, j;
    for (i = 0; i < strlen(t->text); i++) {
        if (t->bold && isalpha(t->text[i])) {
            printf("\033[1m%c\033[0m", t->text[i]);
        } else if (t->italic && isalpha(t->text[i])) {
            printf("\033[3m%c\033[0m", t->text[i]);
        } else if (t->underline && isalpha(t->text[i])) {
            printf("\033[4m%c\033[0m", t->text[i]);
        } else {
            printf("%c", t->text[i]);
        }
        if (++x >= WIDTH) {
            x = 0;
            y++;
        }
    }
}

int main() {
    Text text = {"Hello, World!", 16, 0, 0, 0};
    int x = 0, y = 0;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i >= y && i < y + strlen(text.text) && j >= x && j < x + strlen(text.text)) {
                draw_text(&text, j - x, i - y);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}