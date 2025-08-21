//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 28
#define HEIGHT 31

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    bool edible;
} Cell;

typedef struct {
    Point position;
    int direction;
} PacMan;

typedef struct {
    Cell grid[HEIGHT][WIDTH];
    PacMan pacman;
} Game;

void init_grid(Game *game) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                game->grid[i][j].symbol = '#';
            } else if (i == 1 || i == HEIGHT - 2 || j == 1 || j == WIDTH - 2) {
                game->grid[i][j].symbol = '.';
            } else if (i % 2 == 0 && j % 2 == 0) {
                game->grid[i][j].symbol = 'o';
            } else {
                game->grid[i][j].symbol = ' ';
            }
            game->grid[i][j].edible = false;
        }
    }
}

void init_pacman(Game *game) {
    game->pacman.position.x = 14;
    game->pacman.position.y = 15;
    game->pacman.direction = 0;
}

void draw_game(Game *game) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (game->pacman.position.x == j && game->pacman.position.y == i) {
                printf("%c", '>');
            } else {
                printf("%c", game->grid[i][j].symbol);
            }
        }
        printf("\n");
    }
}

void move_pacman(Game *game) {
    switch (game->pacman.direction) {
        case 0:
            game->pacman.position.x++;
            break;
        case 1:
            game->pacman.position.y++;
            break;
        case 2:
            game->pacman.position.x--;
            break;
        case 3:
            game->pacman.position.y--;
            break;
    }
}

void change_direction(Game *game, int new_direction) {
    if (new_direction >= 0 && new_direction <= 3) {
        game->pacman.direction = new_direction;
    }
}

bool game_over(Game *game) {
    return game->pacman.position.x == 0 || game->pacman.position.x == WIDTH - 1 || game->pacman.position.y == 0 || game->pacman.position.y == HEIGHT - 1;
}

int main() {
    Game game;
    init_grid(&game);
    init_pacman(&game);
    draw_game(&game);

    while (!game_over(&game)) {
        int new_direction;
        scanf("%d", &new_direction);
        change_direction(&game, new_direction);
        move_pacman(&game);
        draw_game(&game);
    }

    printf("Game over!\n");

    return 0;
}