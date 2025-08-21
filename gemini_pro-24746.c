//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
    char c;
} Entity;

Entity player;
Entity enemies[10];
int score;

void init() {
    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;
    player.c = '@';

    for (int i = 0; i < 10; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % HEIGHT;
        enemies[i].c = '!';
    }

    score = 0;
}

void update() {
    char input = getchar();
    switch (input) {
        case 'w':
            player.y--;
            break;
        case 'a':
            player.x--;
            break;
        case 's':
            player.y++;
            break;
        case 'd':
            player.x++;
            break;
    }

    for (int i = 0; i < 10; i++) {
        if (player.x == enemies[i].x && player.y == enemies[i].y) {
            score++;
            enemies[i].x = rand() % WIDTH;
            enemies[i].y = rand() % HEIGHT;
        }
    }
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (player.x == x && player.y == y) {
                putchar(player.c);
            } else {
                for (int i = 0; i < 10; i++) {
                    if (enemies[i].x == x && enemies[i].y == y) {
                        putchar(enemies[i].c);
                        break;
                    }
                }
                if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                    putchar('#');
                } else {
                    putchar(' ');
                }
            }
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

int main() {
    init();
    while (1) {
        update();
        draw();
        usleep(100000);
    }
    return 0;
}