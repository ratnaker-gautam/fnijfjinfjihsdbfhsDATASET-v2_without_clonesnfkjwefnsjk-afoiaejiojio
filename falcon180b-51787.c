//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_FONT_SIZE 8
#define MAX_FONT_STYLES 6
#define MAX_FONT_COLORS 8

typedef struct {
    char *name;
    int style;
    int size;
    int color;
} Font;

Font fonts[MAX_FONT_STYLES] = {
    {"normal", 0, 1, 7},
    {"bold", 1, 1, 7},
    {"italic", 2, 1, 7},
    {"bold_italic", 3, 1, 7},
    {"underline", 4, 1, 7},
    {"strikethrough", 5, 1, 7}
};

typedef struct {
    char *text;
    int font_style;
    int font_size;
    int font_color;
} Text;

void draw_text(Text *text, int x, int y) {
    for (int i = 0; i < strlen(text->text); i++) {
        int c = tolower(text->text[i]);
        if (c >= 'a' && c <= 'z') {
            int font_index = (c - 'a') % fonts[0].size;
            printf("%c", 219 + font_index);
        } else {
            printf("%c", text->text[i]);
        }
    }
}

int main() {
    Text text;
    text.text = "Hello, World!";
    text.font_style = 0;
    text.font_size = 1;
    text.font_color = 7;

    int x = (WIDTH - strlen(text.text) * 8) / 2;
    int y = (HEIGHT - 1) / 2;

    draw_text(&text, x, y);

    return 0;
}