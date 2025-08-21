//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_ITEMS 5
#define NUM_MONSTERS 3

typedef struct {
    int x;
    int y;
    char symbol;
} Entity;

typedef struct {
    char grid[HEIGHT][WIDTH];
    Entity player;
    Entity items[NUM_ITEMS];
    Entity monsters[NUM_MONSTERS];
} Dungeon;

void initialize_dungeon(Dungeon *dungeon) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dungeon->grid[i][j] = '.';
        }
    }

    // Place player
    dungeon->player.x = rand() % WIDTH;
    dungeon->player.y = rand() % HEIGHT;
    dungeon->player.symbol = '@';
    dungeon->grid[dungeon->player.y][dungeon->player.x] = dungeon->player.symbol;

    // Place items
    for (int i = 0; i < NUM_ITEMS; i++) {
        do {
            dungeon->items[i].x = rand() % WIDTH;
            dungeon->items[i].y = rand() % HEIGHT;
        } while (dungeon->grid[dungeon->items[i].y][dungeon->items[i].x] != '.');
        dungeon->items[i].symbol = '*';
        dungeon->grid[dungeon->items[i].y][dungeon->items[i].x] = dungeon->items[i].symbol;
    }

    // Place monsters
    for (int i = 0; i < NUM_MONSTERS; i++) {
        do {
            dungeon->monsters[i].x = rand() % WIDTH;
            dungeon->monsters[i].y = rand() % HEIGHT;
        } while (dungeon->grid[dungeon->monsters[i].y][dungeon->monsters[i].x] != '.');
        dungeon->monsters[i].symbol = 'M';
        dungeon->grid[dungeon->monsters[i].y][dungeon->monsters[i].x] = dungeon->monsters[i].symbol;
    }
}

void print_dungeon(Dungeon *dungeon) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", dungeon->grid[i][j]);
        }
        printf("\n");
    }
}

void move_player(Dungeon *dungeon, int dx, int dy) {
    int new_x = dungeon->player.x + dx;
    int new_y = dungeon->player.y + dy;

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
        // Check for items or monsters
        if (dungeon->grid[new_y][new_x] == '*') {
            printf("You collected an item!\n");
        } else if (dungeon->grid[new_y][new_x] == 'M') {
            printf("You encountered a monster!\n");
        }
        
        // Update player position
        dungeon->grid[dungeon->player.y][dungeon->player.x] = '.';
        dungeon->player.x = new_x;
        dungeon->player.y = new_y;
        dungeon->grid[dungeon->player.y][dungeon->player.x] = dungeon->player.symbol;
    }
}

void shape_shift(Entity *player) {
    player->symbol = (player->symbol == '@') ? '&' : '@';  // Change between '@' and '&'
    printf("You shape-shifted! New form: %c\n", player->symbol);
}

int main() {
    Dungeon dungeon;
    initialize_dungeon(&dungeon);
    
    char command;
    while (1) {
        print_dungeon(&dungeon);
        printf("Enter command (w/a/s/d for movement, t to transform, q to quit): ");
        command = getchar();
        getchar();  // Consume newline

        if (command == 'q') {
            break;
        } else if (command == 'w') {
            move_player(&dungeon, 0, -1);
        } else if (command == 's') {
            move_player(&dungeon, 0, 1);
        } else if (command == 'a') {
            move_player(&dungeon, -1, 0);
        } else if (command == 'd') {
            move_player(&dungeon, 1, 0);
        } else if (command == 't') {
            shape_shift(&dungeon.player);
        }
    }
    return 0;
}