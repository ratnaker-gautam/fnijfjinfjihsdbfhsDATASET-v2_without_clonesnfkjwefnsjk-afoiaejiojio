//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ENTITIES 5

typedef enum { EMPTY, WALL, TREASURE, ENEMY } CellType;

typedef struct {
    int x, y;
    char symbol;
    int health;
} Entity;

typedef struct {
    CellType type;
} Cell;

Cell dungeon[HEIGHT][WIDTH];
Entity player = {0, 0, '@', 100};
Entity enemies[MAX_ENTITIES];
int enemy_count = 0;

void initialize_dungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                dungeon[y][x].type = WALL;
            } else {
                dungeon[y][x].type = (rand() % 10 < 2) ? TREASURE : EMPTY; // 20% chance of treasure
            }
        }
    }
}

void place_enemies() {
    while (enemy_count < MAX_ENTITIES) {
        int x = rand() % (WIDTH - 2) + 1;
        int y = rand() % (HEIGHT - 2) + 1;
        if (dungeon[y][x].type == EMPTY) {
            dungeon[y][x].type = ENEMY;
            enemies[enemy_count++] = (Entity){x, y, 'E', 30};
        }
    }
}

void draw_dungeon() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (player.x == x && player.y == y) {
                putchar(player.symbol);
            } else {
                switch (dungeon[y][x].type) {
                    case WALL: putchar('#'); break;
                    case TREASURE: putchar('$'); break;
                    case ENEMY: putchar('E'); break;
                    case EMPTY: putchar('.'); break;
                }
            }
        }
        putchar('\n');
    }
}

void move_player(int dx, int dy) {
    int new_x = player.x + dx;
    int new_y = player.y + dy;

    if (dungeon[new_y][new_x].type == WALL) {
        printf("You can't go that way!\n");
    } else if (dungeon[new_y][new_x].type == ENEMY) {
        printf("An enemy is here! Get ready to fight!\n");
        // For simplicity, we simulate just a hit
        player.health -= 10;
        printf("You take 10 damage! Health: %d\n", player.health);
    } else if (dungeon[new_y][new_x].type == TREASURE) {
        printf("You found a treasure! Great job!\n");
        dungeon[new_y][new_x].type = EMPTY; // Collect the treasure
    }

    if (player.health > 0) {
        player.x = new_x;
        player.y = new_y;
    } else {
        printf("You have perished... Game Over!\n");
        exit(0);
    }
}

void play_game() {
    char command;
    while (1) {
        draw_dungeon();
        printf("Enter move (w/a/s/d): ");
        scanf(" %c", &command);
        switch (command) {
            case 'w': move_player(0, -1); break; // Up
            case 's': move_player(0, 1); break; // Down
            case 'a': move_player(-1, 0); break; // Left
            case 'd': move_player(1, 0); break; // Right
            default: printf("Invalid command! Try again.\n");
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_dungeon();
    place_enemies();
    play_game();
    return 0;
}