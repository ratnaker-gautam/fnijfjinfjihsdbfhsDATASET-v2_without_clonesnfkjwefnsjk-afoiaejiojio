//GPT-4o-mini DATASET v1.0 Category: Game ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define NUM_TREASURES 3
#define NUM_TRAPS 3

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int treasures_collected;
} Player;

typedef struct {
    Position treasures[NUM_TREASURES];
    Position traps[NUM_TRAPS];
} GameGrid;

void initializeGrid(GameGrid *grid) {
    srand(time(NULL));

    // Place treasures
    for (int i = 0; i < NUM_TREASURES; i++) {
        int x, y;
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while ((grid->treasures[i].x == x && grid->treasures[i].y == y) || (i > 0 && (grid->treasures[i-1].x == x && grid->treasures[i-1].y == y)));
        grid->treasures[i].x = x;
        grid->treasures[i].y = y;
    }

    // Place traps
    for (int j = 0; j < NUM_TRAPS; j++) {
        int x, y;
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while ((grid->traps[j].x == x && grid->traps[j].y == y));
        grid->traps[j].x = x;
        grid->traps[j].y = y;
    }
}

void printGrid(Player players[], GameGrid *grid) {
    printf("\nGrid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int found = 0;
            // Check if there's a player in this cell
            for (int k = 0; k < 2; k++) {
                if (players[k].pos.x == i && players[k].pos.y == j) {
                    printf("P%d ", k + 1);
                    found = 1;
                    break;
                }
            }
            if (!found) {
                // Check for treasures
                for (int t = 0; t < NUM_TREASURES; t++) {
                    if (grid->treasures[t].x == i && grid->treasures[t].y == j) {
                        printf("T ");
                        found = 1;
                        break;
                    }
                }
                // Check for traps
                for (int r = 0; r < NUM_TRAPS; r++) {
                    if (grid->traps[r].x == i && grid->traps[r].y == j) {
                        printf("X ");
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf(". ");
                }
            }
        }
        printf("\n");
    }
}

void movePlayer(Player *player) {
    char move;
    printf("Player %d, enter move (w/a/s/d): ", player->treasures_collected + 1);
    scanf(" %c", &move);
    
    switch(move) {
        case 'w': if (player->pos.x > 0) player->pos.x--; break;
        case 's': if (player->pos.x < GRID_SIZE - 1) player->pos.x++; break;
        case 'a': if (player->pos.y > 0) player->pos.y--; break;
        case 'd': if (player->pos.y < GRID_SIZE - 1) player->pos.y++; break;
        default: printf("Invalid move! Use w/a/s/d.\n");
    }
}

int checkTreasure(Player *player, GameGrid *grid) {
    for (int t = 0; t < NUM_TREASURES; t++) {
        if (player->pos.x == grid->treasures[t].x && player->pos.y == grid->treasures[t].y) {
            grid->treasures[t].x = -1;
            grid->treasures[t].y = -1;
            return 1;
        }
    }
    return 0;
}

int checkTrap(Player *player, GameGrid *grid) {
    for (int r = 0; r < NUM_TRAPS; r++) {
        if (player->pos.x == grid->traps[r].x && player->pos.y == grid->traps[r].y) {
            return 1;
        }
    }
    return 0;
}

int main() {
    GameGrid grid = {0};
    Player players[2] = { {{0, 0}, 0}, {{GRID_SIZE - 1, GRID_SIZE - 1}, 0} };

    initializeGrid(&grid);

    while (1) {
        for (int i = 0; i < 2; i++) {
            printGrid(players, &grid);
            movePlayer(&players[i]);

            if (checkTreasure(&players[i], &grid)) {
                printf("Player %d found a treasure! Total treasures: %d\n", i + 1, ++players[i].treasures_collected);
            }
            if (checkTrap(&players[i], &grid)) {
                printf("Player %d hit a trap! Game over.\n", i + 1);
                return 0;
            }
        }
    }
    
    return 0;
}