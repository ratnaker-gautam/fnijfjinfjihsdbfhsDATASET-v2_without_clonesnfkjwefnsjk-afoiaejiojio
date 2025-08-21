//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_MONSTERS 5
#define MAX_ITEMS 3

typedef struct {
    int x, y;
} Position;

typedef struct {
    char *name;
    Position pos;
} Entity;

char game_map[MAP_HEIGHT][MAP_WIDTH];
Entity player;
Entity monsters[MAX_MONSTERS];
Entity items[MAX_ITEMS];

void initialize_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            game_map[y][x] = '.';
        }
    }
}

void place_entity(Entity *entity, char symbol) {
    game_map[entity->pos.y][entity->pos.x] = symbol;
}

void clear_entity(Entity *entity) {
    game_map[entity->pos.y][entity->pos.x] = '.';
}

void spawn_player() {
    player.name = "Hero";
    player.pos.x = rand() % (MAP_WIDTH - 2) + 1;
    player.pos.y = rand() % (MAP_HEIGHT - 2) + 1;
    place_entity(&player, '@');
}

void spawn_monsters() {
    for (int i = 0; i < MAX_MONSTERS; i++) {
        monsters[i].name = "Monster";
        monsters[i].pos.x = rand() % (MAP_WIDTH - 2) + 1;
        monsters[i].pos.y = rand() % (MAP_HEIGHT - 2) + 1;
        place_entity(&monsters[i], 'M');
    }
}

void spawn_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name = "Potion";
        items[i].pos.x = rand() % (MAP_WIDTH - 2) + 1;
        items[i].pos.y = rand() % (MAP_HEIGHT - 2) + 1;
        place_entity(&items[i], '!');
    }
}

void draw_map() {
    printf("\033[H\033[J"); // Clear screen
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c ", game_map[y][x]);
        }
        printf("\n");
    }
    printf("Player: %s | Position: (%d, %d)\n", player.name, player.pos.x, player.pos.y);
}

int is_valid_position(Position position) {
    return position.x > 0 && position.x < MAP_WIDTH - 1 &&
           position.y > 0 && position.y < MAP_HEIGHT - 1 &&
           game_map[position.y][position.x] == '.';
}

void move_player(int dx, int dy) {
    Position new_pos = {player.pos.x + dx, player.pos.y + dy};
    if (is_valid_position(new_pos)) {
        clear_entity(&player);
        player.pos = new_pos;
        place_entity(&player, '@');
    } else {
        printf("Can't move there!\n");
    }
}

void game_loop() {
    char command;
    while (1) {
        draw_map();
        printf("Move (WASD) or Q to quit: ");
        command = getchar();
        getchar(); // Consume newline
        switch (command) {
            case 'w': move_player(0, -1); break;
            case 's': move_player(0, 1); break;
            case 'a': move_player(-1, 0); break;
            case 'd': move_player(1, 0); break;
            case 'q': exit(0);
            default: printf("Invalid command!\n");
        }
    }
}

int main() {
    srand(time(0));
    initialize_map();
    spawn_player();
    spawn_monsters();
    spawn_items();
    game_loop();
    return 0;
}