//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define DUNGEON_SIZE 5
#define NUM_PLAYERS 2
#define MAX_TREASURES 5
#define MAX_MONSTERS 3

typedef struct {
    int x, y;
    int treasures_collected;
} Player;

char dungeon[DUNGEON_SIZE][DUNGEON_SIZE];
Player players[NUM_PLAYERS];

void generate_dungeon() {
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            int randNum = rand() % 10;
            if (randNum < 2) 
                dungeon[i][j] = 'M'; // Monster
            else if (randNum < 4) 
                dungeon[i][j] = 'T'; // Treasure
            else 
                dungeon[i][j] = '.'; // Empty
        }
    }
}

void print_dungeon() {
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            char isPlayer = '.';
            for (int p = 0; p < NUM_PLAYERS; p++) {
                if (players[p].x == i && players[p].y == j) {
                    isPlayer = 'P';
                }
            }
            printf("%c ", isPlayer == '.' ? dungeon[i][j] : isPlayer);
        }
        printf("\n");
    }
}

void *player_action(void *arg) {
    int player_id = *(int *)arg;
    char action;

    while (1) {
        printf("Player %d, enter command (w/a/s/d to move, q to quit): ", player_id + 1);
        scanf(" %c", &action);

        if (action == 'q') {
            printf("Player %d has quit the game.\n", player_id + 1);
            break;
        }

        int new_x = players[player_id].x;
        int new_y = players[player_id].y;

        if (action == 'w' && new_x > 0) new_x--;
        else if (action == 's' && new_x < DUNGEON_SIZE - 1) new_x++;
        else if (action == 'a' && new_y > 0) new_y--;
        else if (action == 'd' && new_y < DUNGEON_SIZE - 1) new_y++;

        if (dungeon[new_x][new_y] == 'M') {
            printf("Player %d encountered a monster! You were defeated!\n", player_id + 1);
            continue; // Can be expanded with retries/lives
        } else if (dungeon[new_x][new_y] == 'T') {
            players[player_id].treasures_collected++;
            dungeon[new_x][new_y] = '.'; // Remove treasure
            printf("Player %d collected a treasure! Total: %d\n", player_id + 1, players[player_id].treasures_collected);
        }

        players[player_id].x = new_x;
        players[player_id].y = new_y;

        print_dungeon();
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Initialize players' starting positions and treasures
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].x = rand() % DUNGEON_SIZE;
        players[i].y = rand() % DUNGEON_SIZE;
        players[i].treasures_collected = 0;
    }

    generate_dungeon();
    print_dungeon();

    pthread_t threads[NUM_PLAYERS];
    int player_ids[NUM_PLAYERS];

    for (int i = 0; i < NUM_PLAYERS; i++) {
        player_ids[i] = i;
        pthread_create(&threads[i], NULL, player_action, (void *)&player_ids[i]);
    }

    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Game Over!\n");
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d collected %d treasures.\n", i + 1, players[i].treasures_collected);
    }

    return 0;
}