//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    char *text;
    int x, y;
    int color;
} Text;

void draw_text(Text *text) {
    int i, j;
    for (i = 0; i < strlen(text->text); i++) {
        if (isalpha(text->text[i])) {
            for (j = 0; j < 8; j++) {
                printf("%.2X", text->color & 0x0F);
            }
            printf("%c", toupper(text->text[i]));
        } else {
            printf("%.2X", text->color & 0x0F);
            printf("%c", text->text[i]);
        }
    }
}

void generate_art(char *input) {
    int i, j, k;
    Text *texts = malloc(sizeof(Text) * (strlen(input) / 2));

    for (i = 0; i < strlen(input); i += 2) {
        texts[i / 2].text = malloc(sizeof(char) * (strlen(input) - i));
        strncat(texts[i / 2].text, input + i, strlen(input) - i);
        texts[i / 2].x = rand() % WIDTH;
        texts[i / 2].y = rand() % HEIGHT;
        texts[i / 2].color = rand() % 256;
    }

    for (j = 0; j < HEIGHT; j++) {
        for (k = 0; k < WIDTH; k++) {
            for (i = 0; i < strlen(input); i += 2) {
                if (texts[i / 2].x == k && texts[i / 2].y == j) {
                    draw_text(&texts[i / 2]);
                }
            }
        }
        printf("\n");
    }

    for (i = 0; i < strlen(input); i += 2) {
        free(texts[i / 2].text);
        free(texts);
    }
}

int main() {
    char input[1000];
    printf("Enter your text: ");
    fgets(input, sizeof(input), stdin);
    generate_art(input);
    return 0;
}