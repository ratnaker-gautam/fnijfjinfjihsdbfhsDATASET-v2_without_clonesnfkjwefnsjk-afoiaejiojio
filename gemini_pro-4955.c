//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 20

enum Direction {
    NORTH,
    SOUTH,
    EAST,
    WEST
};

struct Player {
    int x;
    int y;
    int health;
};

struct Enemy {
    int x;
    int y;
    int health;
    int speed;
};

char map[WIDTH][HEIGHT];
struct Player player;
struct Enemy enemies[10];
int num_enemies = 0;

void init_game() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            map[i][j] = ' ';
        }
    }

    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;
    player.health = 100;

    num_enemies = 0;
    for (int i = 0; i < 10; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % HEIGHT;
        enemies[i].health = 100;
        enemies[i].speed = rand() % 5 + 1;
    }
}

void draw_map() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (i == player.x && j == player.y) {
                printf("@");
            } else if (map[i][j] == 'E') {
                printf("E");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void update_enemies() {
    for (int i = 0; i < num_enemies; i++) {
        int dx = player.x - enemies[i].x;
        int dy = player.y - enemies[i].y;

        if (abs(dx) > abs(dy)) {
            if (dx > 0) {
                enemies[i].x += enemies[i].speed;
            } else {
                enemies[i].x -= enemies[i].speed;
            }
        } else {
            if (dy > 0) {
                enemies[i].y += enemies[i].speed;
            } else {
                enemies[i].y -= enemies[i].speed;
            }
        }

        if (enemies[i].x == player.x && enemies[i].y == player.y) {
            player.health -= 10;
        }
    }
}

void handle_input() {
    char input = getchar();

    switch (input) {
        case 'w':
            player.y--;
            break;
        case 's':
            player.y++;
            break;
        case 'a':
            player.x--;
            break;
        case 'd':
            player.x++;
            break;
        case 'q':
            exit(0);
            break;
    }
}

int main() {
    srand(time(NULL));

    init_game();

    while (player.health > 0) {
        draw_map();
        update_enemies();
        handle_input();
    }

    printf("Game over!\n");

    return 0;
}