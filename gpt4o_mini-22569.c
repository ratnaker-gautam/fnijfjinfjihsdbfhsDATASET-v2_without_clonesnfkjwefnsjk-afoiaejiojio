//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DUNGEON_WIDTH 10
#define DUNGEON_HEIGHT 10
#define MAX_ENEMIES 5

typedef struct {
    int x, y;
    char symbol;
} Entity;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Entity player;
Entity enemies[MAX_ENEMIES];

void initialize_dungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            dungeon[i][j] = '.';
        }
    }
    
    player.x = DUNGEON_WIDTH / 2;
    player.y = DUNGEON_HEIGHT / 2;
    dungeon[player.y][player.x] = '@';

    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = rand() % DUNGEON_WIDTH;
        enemies[i].y = rand() % DUNGEON_HEIGHT;
        enemies[i].symbol = 'G';
        if (enemies[i].x == player.x && enemies[i].y == player.y) {
            enemies[i].x = (enemies[i].x + 1) % DUNGEON_WIDTH; // prevent spawning on player
        }
        dungeon[enemies[i].y][enemies[i].x] = enemies[i].symbol;
    }
}

void display_dungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            putchar(dungeon[i][j]);
        }
        putchar('\n');
    }
}

void move_player(char direction) {
    dungeon[player.y][player.x] = '.';
    if (direction == 'w' && player.y > 0) player.y--;
    if (direction == 's' && player.y < DUNGEON_HEIGHT - 1) player.y++;
    if (direction == 'a' && player.x > 0) player.x--;
    if (direction == 'd' && player.x < DUNGEON_WIDTH - 1) player.x++;
    
    dungeon[player.y][player.x] = '@';
}

void move_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        int old_x = enemies[i].x;
        int old_y = enemies[i].y;
        dungeon[old_y][old_x] = '.';

        // Move enemy randomly
        int rand_move = rand() % 4; // 0 = up, 1 = down, 2 = left, 3 = right
        if (rand_move == 0 && enemies[i].y > 0) enemies[i].y--;
        if (rand_move == 1 && enemies[i].y < DUNGEON_HEIGHT - 1) enemies[i].y++;
        if (rand_move == 2 && enemies[i].x > 0) enemies[i].x--;
        if (rand_move == 3 && enemies[i].x < DUNGEON_WIDTH - 1) enemies[i].x++;

        dungeon[enemies[i].y][enemies[i].x] = enemies[i].symbol;
    }
}

int main() {
    srand(time(NULL));
    initialize_dungeon();

    while (1) {
        display_dungeon();
        printf("Enter your move (w/a/s/d or q to quit): ");
        char move;
        scanf(" %c", &move);

        if (move == 'q') {
            printf("You escaped the dungeon with your sanity intact! Bye!\n");
            break;
        }

        move_player(move);
        move_enemies();

        // Check for collisions
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (enemies[i].x == player.x && enemies[i].y == player.y) {
                printf("Oh no! A grumpy goblin got you! Better luck next time!\n");
                return 0;
            }
        }
    }

    return 0;
}