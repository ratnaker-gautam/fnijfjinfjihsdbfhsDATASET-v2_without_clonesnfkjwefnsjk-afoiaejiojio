//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
    int x;
    int y;
    char c;
    int color;
} Text;

void init() {
    srand(time(NULL));
}

void draw(Text screen[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (screen[i][j].c!= '\0') {
                printf("%c", screen[i][j].c);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    Text screen[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            screen[i][j].c = '\0';
        }
    }
    int x = 0;
    int y = 0;
    char input[100];
    while (fgets(input, 100, stdin)) {
        for (int i = 0; i < strlen(input); ++i) {
            if (input[i] == '\n') {
                x = 0;
                y += 2;
            } else {
                screen[y][x].c = input[i];
                screen[y][x].color = rand() % 7 + 1;
                ++x;
            }
        }
        draw(screen);
    }
    return 0;
}