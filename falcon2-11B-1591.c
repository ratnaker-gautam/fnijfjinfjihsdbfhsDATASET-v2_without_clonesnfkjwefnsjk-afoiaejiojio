//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct player {
    int x;
    int y;
    int dx;
    int dy;
    int score;
};

struct ghost {
    int x;
    int y;
    int dx;
    int dy;
};

int main() {
    struct player player = {0, 0, 0, 0, 0};
    struct ghost ghost = {0, 0, 0, 0};

    srand(time(NULL));

    int score = 0;

    while (1) {
        printf("Score: %d\n", score);
        printf("Level: %d\n", ++score);

        if (score > 10) {
            printf("Game Over\n");
            break;
        }

        player.x += player.dx;
        player.y += player.dy;

        if (player.x < 0 || player.x > 100 || player.y < 0 || player.y > 100) {
            player.dx = -player.dx;
            player.dy = -player.dy;
        }

        if (player.x == ghost.x && player.y == ghost.y) {
            printf("Game Over\n");
            break;
        }

        ghost.x += ghost.dx;
        ghost.y += ghost.dy;

        if (ghost.x < 0 || ghost.x > 100 || ghost.y < 0 || ghost.y > 100) {
            ghost.dx = -ghost.dx;
            ghost.dy = -ghost.dy;
        }

        if (player.x == 99 || player.y == 99) {
            printf("Level Up\n");
            score += 1;
        }

        if (player.x == 0 && player.y == 0) {
            ghost.x = 0;
            ghost.y = 0;
            ghost.dx = 2;
            ghost.dy = 2;
        }

        if (ghost.x == 99 && ghost.y == 99) {
            player.x = 0;
            player.y = 0;
            player.dx = 2;
            player.dy = 2;
        }
    }

    return 0;
}