//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_LEVEL 10
#define MAX_ROUNDS 100
#define PIXEL_SIZE 10

typedef struct {
    int x;
    int y;
    int width;
    int height;
    int score;
} Position;

typedef struct {
    Position pacman;
    Position ghosts[5];
    int pacman_speed;
    int ghost_speed[5];
    int round;
    int level;
    int score;
} Game;

int get_random_move(int n) {
    srand(time(0));
    return rand() % n;
}

void move_pacman(Game* game, int dx, int dy) {
    game->pacman.x += dx;
    game->pacman.y += dy;
}

void move_ghosts(Game* game) {
    int i;
    for (i = 0; i < game->round; i++) {
        if (game->ghosts[i].x < game->pacman.x) {
            game->ghosts[i].x += game->ghost_speed[i];
        } else if (game->ghosts[i].x > game->pacman.x) {
            game->ghosts[i].x -= game->ghost_speed[i];
        } else if (game->ghosts[i].y < game->pacman.y) {
            game->ghosts[i].y += game->ghost_speed[i];
        } else if (game->ghosts[i].y > game->pacman.y) {
            game->ghosts[i].y -= game->ghost_speed[i];
        }
    }
}

int is_collision(Game* game, Position* a, Position* b) {
    int x_diff = a->x - b->x;
    int y_diff = a->y - b->y;
    if (x_diff == 0 && y_diff == 0) {
        return 1;
    } else if (abs(x_diff) == PIXEL_SIZE && abs(y_diff) == PIXEL_SIZE) {
        return 1;
    } else {
        return 0;
    }
}

void print_game(Game* game) {
    printf("Level: %d\n", game->level);
    printf("Round: %d\n", game->round);
    printf("Score: %d\n", game->score);
    printf("Pacman: (%d, %d)\n", game->pacman.x, game->pacman.y);
    printf("Ghosts: ");
    for (int i = 0; i < game->round; i++) {
        printf("(%d, %d)\n", game->ghosts[i].x, game->ghosts[i].y);
    }
}

int main() {
    srand(time(0));
    Game game;
    game.pacman.x = (rand() % (PIXEL_SIZE * MAX_LEVEL - 1)) * PIXEL_SIZE;
    game.pacman.y = (rand() % (PIXEL_SIZE * MAX_LEVEL - 1)) * PIXEL_SIZE;
    game.ghosts[0].x = game.pacman.x - (PIXEL_SIZE / 2);
    game.ghosts[0].y = game.pacman.y - (PIXEL_SIZE / 2);
    game.ghosts[1].x = game.pacman.x + (PIXEL_SIZE / 2);
    game.ghosts[1].y = game.pacman.y - (PIXEL_SIZE / 2);
    game.ghosts[2].x = game.pacman.x - (PIXEL_SIZE / 2);
    game.ghosts[2].y = game.pacman.y + (PIXEL_SIZE / 2);
    game.ghosts[3].x = game.pacman.x + (PIXEL_SIZE / 2);
    game.ghosts[3].y = game.pacman.y + (PIXEL_SIZE / 2);
    game.ghosts[4].x = game.pacman.x + (PIXEL_SIZE / 2);
    game.ghosts[4].y = game.pacman.y - (PIXEL_SIZE / 2);
    game.round = 1;
    game.level = 1;
    game.pacman_speed = 2;
    game.ghost_speed[0] = -2;
    game.ghost_speed[1] = 2;
    game.ghost_speed[2] = 2;
    game.ghost_speed[3] = -2;
    game.ghost_speed[4] = 2;
    game.score = 0;
    while (game.round <= MAX_ROUNDS) {
        print_game(&game);
        printf("Move (n, e, s, w): ");
        int move = get_random_move(4);
        switch (move) {
            case 0:
                move_pacman(&game, 0, -1);
                break;
            case 1:
                move_pacman(&game, 0, 1);
                break;
            case 2:
                move_pacman(&game, -1, 0);
                break;
            case 3:
                move_pacman(&game, 1, 0);
                break;
            default:
                break;
        }
        move_ghosts(&game);
        if (is_collision(&game, &game.pacman, &game.ghosts[0])) {
            printf("Game over!\n");
            break;
        }
        if (game.round % (PIXEL_SIZE * 10) == 0) {
            game.level++;
        }
        game.round++;
    }
    printf("Congratulations! You completed the game!\n");
    return 0;
}