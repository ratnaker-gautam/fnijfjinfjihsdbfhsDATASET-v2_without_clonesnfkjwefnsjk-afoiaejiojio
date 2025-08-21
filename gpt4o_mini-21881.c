//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define MAX_ROOMS 5
#define MAX_ENEMIES 3
#define PLAYER_SYMBOL 'P'
#define TREASURE_SYMBOL 'T'
#define ENEMY_SYMBOL 'E'
#define FLOOR_SYMBOL '.'
#define WALL_SYMBOL '#'

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Enemy;

typedef struct {
    char grid[MAP_HEIGHT][MAP_WIDTH];
    int room_count;
} Dungeon;

void initialize_dungeon(Dungeon *dungeon) {
    for (int i = 0; i < MAP_HEIGHT; i++)
        for (int j = 0; j < MAP_WIDTH; j++)
            dungeon->grid[i][j] = WALL_SYMBOL;

    dungeon->room_count = 0;
}

void generate_room(Dungeon *dungeon, int start_x, int start_y) {
    for (int i = start_y; i < start_y + 3 && i < MAP_HEIGHT; i++)
        for (int j = start_x; j < start_x + 3 && j < MAP_WIDTH; j++)
            dungeon->grid[i][j] = FLOOR_SYMBOL;
    
    dungeon->room_count++;
}

void generate_dungeon(Dungeon *dungeon) {
    srand(time(NULL));
    int rooms_generated = 0;

    while (rooms_generated < MAX_ROOMS) {
        int rand_x = rand() % (MAP_WIDTH - 2);
        int rand_y = rand() % (MAP_HEIGHT - 2);
        generate_room(dungeon, rand_x, rand_y);
        rooms_generated++;
    }
}

void place_entities(Dungeon *dungeon, Player *player, Enemy enemies[], int *enemy_count) {
    player->x = rand() % MAP_WIDTH;
    player->y = rand() % MAP_HEIGHT;

    dungeon->grid[player->y][player->x] = PLAYER_SYMBOL;

    *enemy_count = 0;

    while (*enemy_count < MAX_ENEMIES) {
        int rand_x = rand() % MAP_WIDTH;
        int rand_y = rand() % MAP_HEIGHT;

        if (dungeon->grid[rand_y][rand_x] == FLOOR_SYMBOL) {
            enemies[*enemy_count].x = rand_x;
            enemies[*enemy_count].y = rand_y;
            dungeon->grid[rand_y][rand_x] = ENEMY_SYMBOL;
            (*enemy_count)++;
        }
    }
}

void display_dungeon(Dungeon *dungeon) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            putchar(dungeon->grid[i][j]);
        }
        putchar('\n');
    }
}

void move_player(Dungeon *dungeon, Player *player, char direction) {
    int new_x = player->x;
    int new_y = player->y;

    if (direction == 'w') new_y--;
    else if (direction == 's') new_y++;
    else if (direction == 'a') new_x--;
    else if (direction == 'd') new_x++;

    if (new_x >= 0 && new_x < MAP_WIDTH && new_y >= 0 && new_y < MAP_HEIGHT &&
        (dungeon->grid[new_y][new_x] == FLOOR_SYMBOL || dungeon->grid[new_y][new_x] == TREASURE_SYMBOL)) {
        
        dungeon->grid[player->y][player->x] = FLOOR_SYMBOL;
        player->x = new_x;
        player->y = new_y;
        dungeon->grid[player->y][player->x] = PLAYER_SYMBOL;
    }
}

int main() {
    Dungeon dungeon;
    Player player;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;

    initialize_dungeon(&dungeon);
    generate_dungeon(&dungeon);
    
    // Place player and enemies
    place_entities(&dungeon, &player, enemies, &enemy_count);

    char command;
    while (1) {
        printf("\n--- Dungeon Explore ---\n");
        display_dungeon(&dungeon);
        
        printf("Enter command (w/a/s/d to move, q to quit): ");
        scanf(" %c", &command);
        
        if (command == 'q') {
            break;
        }
        
        move_player(&dungeon, &player, command);
    }

    printf("Thanks for playing!\n");
    return 0;
}