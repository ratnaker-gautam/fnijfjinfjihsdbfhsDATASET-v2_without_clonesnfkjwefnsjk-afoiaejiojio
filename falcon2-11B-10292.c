//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int score;
    int lives;
} Player;

typedef struct {
    int x;
    int y;
} Ghost;

void printGhost(Ghost g) {
    printf("Ghost at (%d, %d)\n", g.x, g.y);
}

void moveGhost(Ghost *ghost) {
    int dx = rand() % 4 - 2;
    int dy = rand() % 4 - 2;
    ghost->x += dx;
    ghost->y += dy;
}

void printPlayer(Player p) {
    printf("Player at (%d, %d), score: %d, lives: %d\n", p.x, p.y, p.score, p.lives);
}

void movePlayer(Player *player) {
    int dx = (rand() % 4) - 2;
    int dy = (rand() % 4) - 2;
    player->x += dx;
    player->y += dy;
}

int main() {
    srand(time(NULL));
    Player player = {0, 0, 0, 3};
    Ghost ghost = {0, 0};

    while (player.lives > 0) {
        printPlayer(player);
        movePlayer(&player);
        moveGhost(&ghost);
        printf("Score: %d\n", player.score);

        if (player.x == ghost.x && player.y == ghost.y) {
            printf("You died!\n");
            player.lives--;
        }

        if (player.score > 100) {
            printf("You win!\n");
            break;
        }
    }

    return 0;
}