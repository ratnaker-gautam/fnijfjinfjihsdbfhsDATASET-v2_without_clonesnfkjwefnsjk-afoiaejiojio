//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define GRID_SIZE 10
#define NUM_COINS 5
#define NUM_PLAYERS 2

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int coins_collected;
} Player;

char grid[GRID_SIZE][GRID_SIZE];
Player players[NUM_PLAYERS];

void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
    for (int i = 0; i < NUM_COINS; i++) {
        int x, y;
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while (grid[x][y] != '.');
        grid[x][y] = 'C';  // Place coin
    }
}

void print_grid() {
    system("clear");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == players[0].pos.x && j == players[0].pos.y) {
                printf("P1 ");
            } else if (i == players[1].pos.x && j == players[1].pos.y) {
                printf("P2 ");
            } else {
                printf("%c  ", grid[i][j]);
            }
        }
        printf("\n");
    }
    printf("\nPlayer 1 Coins: %d\n", players[0].coins_collected);
    printf("Player 2 Coins: %d\n", players[1].coins_collected);
}

int distance(Position a, Position b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

Position find_closest_coin(Player *player) {
    Position closest_coin = {-1, -1};
    int min_distance = GRID_SIZE * 2;

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == 'C') {
                int dist = distance(player->pos, (Position){i, j});
                if (dist < min_distance) {
                    min_distance = dist;
                    closest_coin = (Position){i, j};
                }
            }
        }
    }
    return closest_coin;
}

void move_player(Player *player) {
    Position closest_coin = find_closest_coin(player);

    if (closest_coin.x == -1) {
        return;  // No coins left
    }

    if (player->pos.x < closest_coin.x) player->pos.x++;
    else if (player->pos.x > closest_coin.x) player->pos.x--;

    if (player->pos.y < closest_coin.y) player->pos.y++;
    else if (player->pos.y > closest_coin.y) player->pos.y--;

    if (player->pos.x == closest_coin.x && player->pos.y == closest_coin.y) {
        player->coins_collected++;
        grid[closest_coin.x][closest_coin.y] = '.';  // Collect coin
    }
}

int main() {
    srand(time(NULL));
    
    // Initialize players at random starting positions
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].pos.x = rand() % GRID_SIZE;
        players[i].pos.y = rand() % GRID_SIZE;
        players[i].coins_collected = 0;
    }

    initialize_grid();

    while (1) {
        print_grid();
        
        for (int i = 0; i < NUM_PLAYERS; i++) {
            move_player(&players[i]);
        }
        
        sleep(1); // Delay for visibility
    }

    return 0;
}