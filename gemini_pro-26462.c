//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <stdbool.h>

#define WIDTH  80
#define HEIGHT 24

typedef struct {
    int x;
    int y;
    char c;
} Entity;

Entity player;
char grid[WIDTH][HEIGHT];
int score;

void init() {
    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;
    player.c = '@';

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = ' ';
        }
    }

    score = 0;
}

void draw() {
    system("clear");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[j][i]);
        }
        printf("\n");
    }

    printf("Score: %d\n", score);
}

void input() {
    struct termios old, new;
    tcgetattr(STDIN_FILENO, &old);
    new = old;
    new.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new);

    char c = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &old);

    switch (c) {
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
        case 'q':
            exit(0);
        default:
            break;
    }
}

void update() {
    if (player.x < 0) {
        player.x = WIDTH - 1;
    } else if (player.x >= WIDTH) {
        player.x = 0;
    }
    if (player.y < 0) {
        player.y = HEIGHT - 1;
    } else if (player.y >= HEIGHT) {
        player.y = 0;
    }

    grid[player.x][player.y] = player.c;
}

int main() {
    init();

    while (true) {
        input();
        update();
        draw();
        usleep(100000);
    }

    return 0;
}