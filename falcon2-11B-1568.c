//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <math.h>
#include <string.h>

typedef struct {
    int x, y, score;
} Player;

typedef struct {
    int x, y, score;
} Ghost;

void create_player(Player* player) {
    srand(time(0));
    player->x = rand() % 50;
    player->y = rand() % 50;
    player->score = 0;
}

void create_ghost(Ghost* ghost) {
    srand(time(0));
    ghost->x = rand() % 50;
    ghost->y = rand() % 50;
    ghost->score = 0;
}

void move_player(Player* player, int dir) {
    switch (dir) {
        case 0: // up
            if (player->y > 0)
                player->y--;
            break;
        case 1: // down
            if (player->y < 49)
                player->y++;
            break;
        case 2: // left
            if (player->x > 0)
                player->x--;
            break;
        case 3: // right
            if (player->x < 49)
                player->x++;
            break;
        default:
            break;
    }
}

void move_ghost(Ghost* ghost, int dir) {
    switch (dir) {
        case 0: // up
            if (ghost->y > 0)
                ghost->y--;
            break;
        case 1: // down
            if (ghost->y < 49)
                ghost->y++;
            break;
        case 2: // left
            if (ghost->x > 0)
                ghost->x--;
            break;
        case 3: // right
            if (ghost->x < 49)
                ghost->x++;
            break;
        default:
            break;
    }
}

void draw_player(Player* player) {
    printf("Player (%d, %d)\n", player->x, player->y);
}

void draw_ghost(Ghost* ghost) {
    printf("Ghost (%d, %d)\n", ghost->x, ghost->y);
}

int main() {
    Player player;
    Ghost ghost;
    create_player(&player);
    create_ghost(&ghost);

    while (1) {
        move_player(&player, 'a');
        move_ghost(&ghost, 'A');
        draw_player(&player);
        draw_ghost(&ghost);
        printf("\n");
        usleep(100000); // 100 ms delay
    }

    return 0;
}