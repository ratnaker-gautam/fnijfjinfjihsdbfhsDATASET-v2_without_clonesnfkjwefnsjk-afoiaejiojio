//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    char *text;
    int x, y;
    int color;
} Text;

void draw_text(Text *text) {
    int i;
    for (i = 0; i < strlen(text->text); i++) {
        printf("%c", text->text[i]);
    }
}

void draw_texts(Text *texts, int count) {
    int i;
    for (i = 0; i < count; i++) {
        draw_text(&texts[i]);
    }
}

void clear_screen() {
    printf("\033[H\033[J");
}

int main() {
    Text texts[HEIGHT];
    int count = 0;
    int i, j;
    char input[WIDTH];
    char *token;

    srand(time(NULL));
    clear_screen();

    while (count < HEIGHT) {
        printf("Enter some text: ");
        fgets(input, WIDTH, stdin);

        token = strtok(input, " ");
        while (token!= NULL) {
            if (count >= HEIGHT) {
                break;
            }

            Text new_text;
            new_text.text = strdup(token);
            new_text.x = rand() % WIDTH;
            new_text.y = rand() % HEIGHT;
            new_text.color = rand() % 7 + 1;

            texts[count] = new_text;
            count++;

            token = strtok(NULL, " ");
        }
    }

    while (1) {
        clear_screen();
        draw_texts(texts, HEIGHT);
        usleep(100000);
    }

    return 0;
}