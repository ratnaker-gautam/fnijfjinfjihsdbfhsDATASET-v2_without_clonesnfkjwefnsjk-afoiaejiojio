//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10
#define NUM_MONSTERS 5
#define NUM_TREASURES 3

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    char symbol;
    int health;
} Entity;

Entity player;
Entity monsters[NUM_MONSTERS];
Entity treasures[NUM_TREASURES];
char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];

void init_dungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            dungeon[i][j] = '.';
        }
    }
}

void place_player() {
    player.pos.x = rand() % (DUNGEON_WIDTH - 2) + 1;
    player.pos.y = rand() % (DUNGEON_HEIGHT - 2) + 1;
    dungeon[player.pos.y][player.pos.x] = '@';
    player.health = 100;
}

void place_monsters() {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        do {
            monsters[i].pos.x = rand() % (DUNGEON_WIDTH - 2) + 1;
            monsters[i].pos.y = rand() % (DUNGEON_HEIGHT - 2) + 1;
        } while (dungeon[monsters[i].pos.y][monsters[i].pos.x] != '.');
        monsters[i].symbol = 'M';
        monsters[i].health = 50;
        dungeon[monsters[i].pos.y][monsters[i].pos.x] = monsters[i].symbol;
    }
}

void place_treasures() {
    for (int i = 0; i < NUM_TREASURES; i++) {
        do {
            treasures[i].pos.x = rand() % (DUNGEON_WIDTH - 2) + 1;
            treasures[i].pos.y = rand() % (DUNGEON_HEIGHT - 2) + 1;
        } while (dungeon[treasures[i].pos.y][treasures[i].pos.x] != '.');
        treasures[i].symbol = '$';
        dungeon[treasures[i].pos.y][treasures[i].pos.x] = treasures[i].symbol;
    }
}

void display_dungeon() {
    system("clear");
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            printf("%c", dungeon[i][j]);
        }
        printf("\n");
    }
    printf("Health: %d\n", player.health);
}

void move_player(int dx, int dy) {
    int new_x = player.pos.x + dx;
    int new_y = player.pos.y + dy;
    if (new_x >= 0 && new_x < DUNGEON_WIDTH && new_y >= 0 && new_y < DUNGEON_HEIGHT) {
        if (dungeon[new_y][new_x] == '.') {
            dungeon[player.pos.y][player.pos.x] = '.';
            player.pos.x = new_x;
            player.pos.y = new_y;
            dungeon[player.pos.y][player.pos.x] = '@';
        } else if (dungeon[new_y][new_x] == 'M') {
            printf("Fight with monster!\n");
            player.health -= 10;  // Simple combat
            if (player.health <= 0) {
                printf("Game Over!\n");
                exit(0);
            }
            dungeon[new_y][new_x] = '.';
        } else if (dungeon[new_y][new_x] == '$') {
            printf("You found a treasure!\n");
            dungeon[new_y][new_x] = '.';
        }
    }
}

int main() {
    srand(time(NULL));
    init_dungeon();
    place_player();
    place_monsters();
    place_treasures();

    char command;
    while (1) {
        display_dungeon();
        printf("Move (w/a/s/d): ");
        scanf(" %c", &command);
        if (command == 'w') move_player(0, -1);
        else if (command == 's') move_player(0, 1);
        else if (command == 'a') move_player(-1, 0);
        else if (command == 'd') move_player(1, 0);
    }
    return 0;
}