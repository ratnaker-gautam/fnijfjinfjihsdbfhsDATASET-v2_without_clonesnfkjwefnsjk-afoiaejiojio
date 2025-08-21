//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int x;
    int y;
    char c;
} Point;

Point player;
int score = 0;
int level = 1;
char grid[MAX_SIZE][MAX_SIZE];

void draw_grid() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    player.x += dx;
    player.y += dy;
    if (grid[player.x][player.y] == '*') {
        score++;
        grid[player.x][player.y] = ' ';
    }
    if (grid[player.x][player.y] == 'X') {
        printf("Game over! Your score: %d\n", score);
        exit(0);
    }
}

void generate_level() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            grid[i][j] = ' ';
        }
    }

    for (int i = 0; i < level; i++) {
        int x = rand() % MAX_SIZE;
        int y = rand() % MAX_SIZE;
        grid[x][y] = '*';
    }

    player.x = 0;
    player.y = 0;
    grid[player.x][player.y] = 'P';
}

int main() {
    srand(time(NULL));
    generate_level();
    while (1) {
        system("clear");
        draw_grid();
        printf("Score: %d\nLevel: %d\n", score, level);

        char c = getchar();
        switch (c) {
            case 'w':
                move_player(0, -1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'd':
                move_player(1, 0);
                break;
        }

        if (score == level * 10) {
            level++;
            generate_level();
        }
    }

    return 0;
}