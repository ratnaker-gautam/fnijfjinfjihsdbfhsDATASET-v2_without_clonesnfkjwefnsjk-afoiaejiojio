//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_MONSTERS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    char symbol;
    Position pos;
    int health;
} Entity;

void initialize_map(char map[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map[y][x] = '.';
        }
    }
}

void place_entities(char map[HEIGHT][WIDTH], Entity *player, Entity monsters[], int monster_count) {
    map[player->pos.y][player->pos.x] = player->symbol;

    for (int i = 0; i < monster_count; i++) {
        map[monsters[i].pos.y][monsters[i].pos.x] = monsters[i].symbol;
    }
}

void print_map(char map[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

Position random_position() {
    Position pos;
    pos.x = rand() % WIDTH;
    pos.y = rand() % HEIGHT;
    return pos;
}

void spawn_monsters(Entity monsters[], int monster_count) {
    for (int i = 0; i < monster_count; i++) {
        monsters[i].symbol = 'M';
        monsters[i].health = rand() % 20 + 1; // Random health between 1-20
        monsters[i].pos = random_position();
    }
}

bool is_position_free(char map[HEIGHT][WIDTH], Position pos) {
    return map[pos.y][pos.x] == '.';
}

void move_player(Entity *player, char direction, char map[HEIGHT][WIDTH]) {
    Position next_pos = player->pos;

    switch (direction) {
        case 'w': next_pos.y--; break; // Up
        case 's': next_pos.y++; break; // Down
        case 'a': next_pos.x--; break; // Left
        case 'd': next_pos.x++; break; // Right
        default: return;
    }

    if (next_pos.x >= 0 && next_pos.x < WIDTH && next_pos.y >= 0 && next_pos.y < HEIGHT) {
        player->pos = next_pos;
    }
}

void game_loop(Entity *player, Entity monsters[], int monster_count) {
    char map[HEIGHT][WIDTH];
    char input;
    bool running = true;

    initialize_map(map);
    place_entities(map, player, monsters, monster_count);

    while (running) {
        print_map(map);
        printf("Your health: %d\n", player->health);
        printf("Enter WASD to move or Q to quit: ");
        scanf(" %c", &input);

        if (input == 'q') running = false;

        move_player(player, input, map);

        // Clear the map and place entities again
        initialize_map(map);
        place_entities(map, player, monsters, monster_count);
    }
}

int main() {
    srand(time(NULL));

    Entity player;
    player.symbol = 'P';
    player.pos = random_position();
    player.health = 100;

    Entity monsters[MAX_MONSTERS];
    spawn_monsters(monsters, MAX_MONSTERS);

    game_loop(&player, monsters, MAX_MONSTERS);
    return 0;
}