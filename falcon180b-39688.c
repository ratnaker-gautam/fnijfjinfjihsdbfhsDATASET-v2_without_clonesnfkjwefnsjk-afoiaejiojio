//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 24
#define CHAR_SET "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789! @#$%^&*()_+-=[]{}|;:,.<>/? ~`"

void draw_char(char c, int x, int y) {
    printf("%c", c);
}

void draw_string(char* str, int x, int y) {
    int i = 0;
    while (str[i]) {
        draw_char(str[i], x, y);
        x += 8;
        i++;
    }
}

void draw_text_to_ascii_art(char* text) {
    int text_length = strlen(text);
    int rows = (text_length + WIDTH - 1) / WIDTH;
    int cols = WIDTH;
    int char_index = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            draw_char(CHAR_SET[char_index % strlen(CHAR_SET)], j * 8, i * 8);
            char_index++;
        }
    }

    int x = 0;
    int y = 0;

    for (int i = 0; i < text_length; i++) {
        char c = text[i];
        if (c == '\n') {
            x = 0;
            y += 8;
        } else {
            draw_char(c, x, y);
            x += 8;
        }
    }
}

int main() {
    char input_text[1024];

    printf("Enter the text to convert to ASCII art:\n");
    if (fgets(input_text, sizeof(input_text), stdin) == NULL) {
        printf("Error: Input too long.\n");
        return 1;
    }

    draw_text_to_ascii_art(input_text);

    return 0;
}