//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25
#define CHARACTER_SET "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789,.!?@#$%^&*()_-=+[{]}\\|;:'\",<.>/?`~"

struct character {
    int x;
    int y;
    char c;
};

void generate_text_art(char *text) {
    int len = strlen(text);
    struct character *chars = malloc(sizeof(struct character) * len);
    int x = 0, y = 0;

    for (int i = 0; i < len; i++) {
        chars[i].x = x;
        chars[i].y = y;
        chars[i].c = tolower(text[i]);

        if (chars[i].c == '\n') {
            x = 0;
            y++;
        } else {
            x++;
        }
    }

    for (int i = 0; i < len; i++) {
        printf("%c", CHARACTER_SET[chars[i].c % strlen(CHARACTER_SET)]);
    }
}

int main() {
    srand(time(NULL));
    char text[MAX_WIDTH * MAX_HEIGHT];

    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        text[i] = CHARACTER_SET[rand() % strlen(CHARACTER_SET)];
    }

    generate_text_art(text);

    return 0;
}