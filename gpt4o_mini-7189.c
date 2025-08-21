//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define MAX_MONSTERS 5
#define MAX_TREASURES 3
#define EMPTY '.'
#define PLAYER 'P'
#define MONSTER 'M'
#define TREASURE 'T'

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Monster;

typedef struct {
    int x, y;
} Treasure;

char dungeon[MAP_HEIGHT][MAP_WIDTH];
Player player;
Monster monsters[MAX_MONSTERS];
Treasure treasures[MAX_TREASURES];

void init_dungeon() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            dungeon[i][j] = EMPTY;
        }
    }
   
    // Place player
    player.x = MAP_WIDTH / 2;
    player.y = MAP_HEIGHT / 2;
    dungeon[player.y][player.x] = PLAYER; 

    // Place monsters
    srand(time(NULL));
    for (int i = 0; i < MAX_MONSTERS; i++) {
        int x, y;
        do {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        } while (dungeon[y][x] != EMPTY);

        monsters[i].x = x;
        monsters[i].y = y;
        dungeon[y][x] = MONSTER;
    }

    // Place treasures
    for (int i = 0; i < MAX_TREASURES; i++) {
        int x, y;
        do {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        } while (dungeon[y][x] != EMPTY);

        treasures[i].x = x;
        treasures[i].y = y;
        dungeon[y][x] = TREASURE;
    }
}

void display_dungeon() {
    system("clear");
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            putchar(dungeon[i][j]);
        }
        putchar('\n');
    }
}

void move_player(int new_x, int new_y) {
    if (new_x >= 0 && new_x < MAP_WIDTH && new_y >= 0 && new_y < MAP_HEIGHT) {
        if (dungeon[new_y][new_x] == MONSTER) {
            printf("A monster attacks you!\n");
            // Simple combat: just remove monster
            dungeon[new_y][new_x] = EMPTY;
        } else if (dungeon[new_y][new_x] == TREASURE) {
            printf("You found a treasure!\n");
            dungeon[new_y][new_x] = EMPTY;
        }

        // Move player
        dungeon[player.y][player.x] = EMPTY;
        player.x = new_x;
        player.y = new_y;
        dungeon[player.y][player.x] = PLAYER;
    }
}

int main() {
    char input;
    init_dungeon();
    
    while (1) {
        display_dungeon();
        printf("Move with WASD (W=up, S=down, A=left, D=right, Q=quit): ");
        input = getchar();
        getchar(); // To consume newline
        
        switch (input) {
            case 'w': move_player(player.x, player.y - 1); break;
            case 's': move_player(player.x, player.y + 1); break;
            case 'a': move_player(player.x - 1, player.y); break;
            case 'd': move_player(player.x + 1, player.y); break;
            case 'q': printf("Exiting game. Goodbye!\n"); return 0;
            default: printf("Invalid move! Please use WASD keys.\n");
        }

        sleep(1); // Slow down game loop
    }

    return 0;
}