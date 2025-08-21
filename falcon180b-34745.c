//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    char *text;
    int x, y;
} Text;

void draw_text(const char *text, int x, int y) {
    int len = strlen(text);
    for (int i = 0; i < len; i++) {
        printf("%c", text[i]);
    }
}

void draw_ascii_art(const char *ascii_art) {
    int x = 0, y = 0;
    for (int i = 0; i < strlen(ascii_art); i++) {
        if (ascii_art[i] == '\n') {
            x = 0;
            y++;
        } else {
            draw_text(ascii_art + i, x, y);
            x += 8;
        }
    }
}

int main() {
    char input[1024];
    printf("Enter some text: ");
    fgets(input, sizeof(input), stdin);

    int text_count = 0;
    Text texts[100];

    char *token = strtok(input, "\n");
    while (token!= NULL) {
        if (text_count >= 100) {
            printf("Too many texts.\n");
            return 1;
        }
        int text_len = strlen(token);
        if (text_len > WIDTH - 2) {
            printf("Text too long.\n");
            return 1;
        }
        texts[text_count].text = token;
        texts[text_count].x = (WIDTH - text_len) / 2;
        texts[text_count].y = HEIGHT / 2 + text_count * 8;
        text_count++;
        token = strtok(NULL, "\n");
    }

    for (int i = 0; i < text_count; i++) {
        draw_text(texts[i].text, texts[i].x, texts[i].y);
    }

    return 0;
}