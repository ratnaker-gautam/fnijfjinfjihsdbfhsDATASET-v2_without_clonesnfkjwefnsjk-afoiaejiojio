//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_MONSTERS 5

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    char symbol;
    int health;
    int attack;
} Entity;

void initialize_map(char map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = '.';
        }
    }
}

void place_entity(char map[MAP_HEIGHT][MAP_WIDTH], Entity *entity) {
    map[entity->pos.y][entity->pos.x] = entity->symbol;
}

void print_map(char map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

Position generate_random_position() {
    Position pos;
    pos.x = rand() % MAP_WIDTH;
    pos.y = rand() % MAP_HEIGHT;
    return pos;
}

void create_monsters(Entity monsters[NUM_MONSTERS]) {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        monsters[i].pos = generate_random_position();
        monsters[i].symbol = 'M';
        monsters[i].health = 10 + rand() % 10;
        monsters[i].attack = 1 + rand() % 4;
    }
}

void spawn_player(Entity *player) {
    player->pos.x = MAP_WIDTH / 2;
    player->pos.y = MAP_HEIGHT / 2;
    player->symbol = '@';
    player->health = 20;
    player->attack = 3;
}

int main() {
    srand(time(NULL));
    
    char map[MAP_HEIGHT][MAP_WIDTH];
    Entity player;
    Entity monsters[NUM_MONSTERS];

    initialize_map(map);
    spawn_player(&player);
    create_monsters(monsters);

    // Place player on map
    place_entity(map, &player);

    // Place monsters on map
    for (int i = 0; i < NUM_MONSTERS; i++) {
        place_entity(map, &monsters[i]);
    }

    printf("Welcome to the Rogue-like Game!\n");
    printf("You are represented by '@' and monsters by 'M'.\n");
    printf("The map layout:\n");
    print_map(map);

    char command;
    while (player.health > 0) {
        printf("\nYour health: %d. Enter movement command (wasd): ", player.health);
        scanf(" %c", &command);
        Position new_pos = player.pos;

        switch (command) {
            case 'w': new_pos.y--; break;
            case 's': new_pos.y++; break;
            case 'a': new_pos.x--; break;
            case 'd': new_pos.x++; break;
            default: continue;
        }

        // Check boundaries
        if (new_pos.x < 0 || new_pos.x >= MAP_WIDTH || new_pos.y < 0 || new_pos.y >= MAP_HEIGHT) {
            printf("Can't move outside the map!\n");
            continue;
        }

        // Check for monsters
        int monster_encountered = 0;
        for (int i = 0; i < NUM_MONSTERS; i++) {
            if (monsters[i].pos.x == new_pos.x && monsters[i].pos.y == new_pos.y) {
                monster_encountered = 1;
                printf("You encountered a monster! (Health: %d)\n", monsters[i].health);
                while (monsters[i].health > 0 && player.health > 0) {
                    monsters[i].health -= player.attack;
                    printf("You attack! Monster health: %d\n", monsters[i].health);
                    if (monsters[i].health > 0) {
                        player.health -= monsters[i].attack;
                        printf("Monster attacks back! Your health: %d\n", player.health);
                    }
                }

                if (player.health <= 0) {
                    printf("You have been defeated! Game over.\n");
                    return 0;
                }
                break;
            }
        }

        if (!monster_encountered) {
            // Move player
            map[player.pos.y][player.pos.x] = '.';
            player.pos = new_pos;
            map[player.pos.y][player.pos.x] = player.symbol;
        }

        printf("The map layout:\n");
        print_map(map);
    }

    printf("You survived the dungeon! Congratulations!\n");
    return 0;
}