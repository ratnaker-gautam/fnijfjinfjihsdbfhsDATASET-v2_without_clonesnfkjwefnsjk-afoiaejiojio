//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 10
#define DUNGEON_HEIGHT 10
#define NUM_MONSTERS 5
#define NUM_TREASURES 3

typedef struct {
    char symbol;
    int x;
    int y;
} Entity;

void init_dungeon(char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH], Entity monsters[], Entity treasures[], Entity *player);
void print_dungeon(char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH], Entity player);
int move_player(Entity *player, char direction, char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH]);
void generate_entities(Entity entities[], int num, char symbol, char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH]);
int check_collision(Entity a, Entity b);
void clear_entity(Entity entity, char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH]);

int main() {
    char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
    Entity monsters[NUM_MONSTERS];
    Entity treasures[NUM_TREASURES];
    Entity player = {'@', DUNGEON_HEIGHT / 2, DUNGEON_WIDTH / 2}; // Start player in the middle

    init_dungeon(dungeon, monsters, treasures, &player);
    
    char command;
    do {
        print_dungeon(dungeon, player);
        printf("Enter command (w/a/s/d to move, q to quit): ");
        scanf(" %c", &command);
        
        if (move_player(&player, command, dungeon)) {
            for (int i = 0; i < NUM_MONSTERS; i++) {
                if (check_collision(player, monsters[i])) {
                    printf("You encountered a monster!\n");
                    return 0; // Game over
                }
            }
        }
    } while (command != 'q');

    return 0;
}

void init_dungeon(char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH], Entity monsters[], Entity treasures[], Entity *player) {
    srand(time(NULL));

    // Initialize the dungeon
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            dungeon[i][j] = '.';
        }
    }

    // Generate monsters
    generate_entities(monsters, NUM_MONSTERS, 'M', dungeon);
    // Generate treasures
    generate_entities(treasures, NUM_TREASURES, 'T', dungeon);
    // Place player
    dungeon[player->y][player->x] = player->symbol;
}

void print_dungeon(char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH], Entity player) {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            printf("%c ", dungeon[i][j]);
        }
        printf("\n");
    }
}

int move_player(Entity *player, char direction, char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH]) {
    int new_x = player->x;
    int new_y = player->y;

    switch (direction) {
        case 'w': new_y--; break; // Up
        case 's': new_y++; break; // Down
        case 'a': new_x--; break; // Left
        case 'd': new_x++; break; // Right
        default: return 0; // Invalid move
    }

    // Check boundaries
    if (new_x < 0 || new_x >= DUNGEON_WIDTH || new_y < 0 || new_y >= DUNGEON_HEIGHT) {
        return 0; // Invalid move
    }

    // Move player
    clear_entity(*player, dungeon);
    player->x = new_x;
    player->y = new_y;
    dungeon[player->y][player->x] = player->symbol;
    return 1; // Successful move
}

void generate_entities(Entity entities[], int num, char symbol, char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH]) {
    for (int i = 0; i < num; i++) {
        int x, y;
        do {
            x = rand() % DUNGEON_WIDTH;
            y = rand() % DUNGEON_HEIGHT;
        } while (dungeon[y][x] != '.'); // Ensure empty space
        
        entities[i] = (Entity){symbol, x, y};
        dungeon[y][x] = symbol; // Place entity in dungeon
    }
}

int check_collision(Entity a, Entity b) {
    return (a.x == b.x && a.y == b.y);
}

void clear_entity(Entity entity, char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH]) {
    dungeon[entity.y][entity.x] = '.'; // Reset position in dungeon
}