//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ENEMIES 10

typedef struct {
    int x, y;
    int dx, dy;
    char symbol;
} Enemy;

Enemy enemies[MAX_ENEMIES];
int num_enemies;

char map[HEIGHT][WIDTH];

int player_x, player_y;

int score;

void draw_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player_x && y == player_y) {
                map[y][x] = '@';
            } else if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                map[y][x] = '#';
            } else {
                map[y][x] = ' ';
            }
        }
    }

    for (int i = 0; i < num_enemies; i++) {
        map[enemies[i].y][enemies[i].x] = enemies[i].symbol;
    }
}

void print_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    player_x += dx;
    player_y += dy;

    if (player_x < 0) {
        player_x = 0;
    } else if (player_x >= WIDTH) {
        player_x = WIDTH - 1;
    }

    if (player_y < 0) {
        player_y = 0;
    } else if (player_y >= HEIGHT) {
        player_y = HEIGHT - 1;
    }
}

void move_enemies() {
    for (int i = 0; i < num_enemies; i++) {
        enemies[i].x += enemies[i].dx;
        enemies[i].y += enemies[i].dy;

        if (enemies[i].x < 0 || enemies[i].x >= WIDTH || enemies[i].y < 0 || enemies[i].y >= HEIGHT) {
            enemies[i].dx = -enemies[i].dx;
            enemies[i].dy = -enemies[i].dy;
        }
    }
}

int check_collisions() {
    for (int i = 0; i < num_enemies; i++) {
        if (enemies[i].x == player_x && enemies[i].y == player_y) {
            return 1;
        }
    }

    return 0;
}

void generate_enemies() {
    srand(time(NULL));

    num_enemies = rand() % MAX_ENEMIES + 1;

    for (int i = 0; i < num_enemies; i++) {
        enemies[i].x = rand() % (WIDTH - 2) + 1;
        enemies[i].y = rand() % (HEIGHT - 2) + 1;
        enemies[i].dx = rand() % 3 - 1;
        enemies[i].dy = rand() % 3 - 1;
        enemies[i].symbol = 'E';
    }
}

int main() {
    player_x = WIDTH / 2;
    player_y = HEIGHT / 2;

    score = 0;

    generate_enemies();

    while (1) {
        draw_map();
        print_map();

        if (check_collisions()) {
            printf("Game over! Score: %d\n", score);
            break;
        }

        move_enemies();

        char input;
        scanf(" %c", &input);

        switch (input) {
            case 'w':
                move_player(0, -1);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 'd':
                move_player(1, 0);
                break;
            case 'q':
                return 0;
        }

        score++;
    }

    return 0;
}