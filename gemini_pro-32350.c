//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <time.h>

#define GRID_SIZE 10
#define MAX_LENGTH 10
#define MAX_SCORE 100

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    int score;
    Position position;
} Player;

typedef struct {
    int x;
    int y;
    int value;
} Item;

typedef struct {
    char grid[GRID_SIZE][GRID_SIZE];
    Player player;
    Item item;
} Game;

void init_game(Game *game) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            game->grid[i][j] = ' ';
        }
    }

    game->player.score = 0;
    game->player.position.x = GRID_SIZE / 2;
    game->player.position.y = GRID_SIZE / 2;

    game->item.x = rand() % GRID_SIZE;
    game->item.y = rand() % GRID_SIZE;
    game->item.value = rand() % 10;
}

void draw_game(Game *game) {
    system("clear");

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (game->player.position.x == i && game->player.position.y == j) {
                printf("@");
            } else if (game->item.x == i && game->item.y == j) {
                printf("$");
            } else {
                printf("%c", game->grid[i][j]);
            }
        }
        printf("\n");
    }

    printf("Score: %d\n", game->player.score);
}

void move_player(Game *game, Direction direction) {
    switch (direction) {
        case UP:
            if (game->player.position.x > 0) {
                game->player.position.x--;
            }
            break;
        case DOWN:
            if (game->player.position.x < GRID_SIZE - 1) {
                game->player.position.x++;
            }
            break;
        case LEFT:
            if (game->player.position.y > 0) {
                game->player.position.y--;
            }
            break;
        case RIGHT:
            if (game->player.position.y < GRID_SIZE - 1) {
                game->player.position.y++;
            }
            break;
    }
}

void check_collision(Game *game) {
    if (game->player.position.x == game->item.x && game->player.position.y == game->item.y) {
        game->player.score += game->item.value;
        game->item.x = rand() % GRID_SIZE;
        game->item.y = rand() % GRID_SIZE;
        game->item.value = rand() % 10;
    }
}

int main() {
    srand(time(NULL));

    Game game;
    init_game(&game);

    draw_game(&game);

    while (game.player.score < MAX_SCORE) {
        char input[MAX_LENGTH];
        scanf("%s", input);

        Direction direction;
        if (strcmp(input, "w") == 0) {
            direction = UP;
        } else if (strcmp(input, "s") == 0) {
            direction = DOWN;
        } else if (strcmp(input, "a") == 0) {
            direction = LEFT;
        } else if (strcmp(input, "d") == 0) {
            direction = RIGHT;
        } else {
            continue;
        }

        move_player(&game, direction);
        check_collision(&game);
        draw_game(&game);
    }

    printf("You win!\n");

    return 0;
}