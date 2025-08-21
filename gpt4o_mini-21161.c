//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_WIDTH 20
#define MAX_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_WIDTH 4
#define ROOM_HEIGHT 3

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    char symbol;
} Entity;

char dungeon[MAX_HEIGHT][MAX_WIDTH];
Entity player;
Entity enemies[10];
int enemy_count = 0;

void initialize_dungeon() {
    for (int y = 0; y < MAX_HEIGHT; y++) {
        for (int x = 0; x < MAX_WIDTH; x++) {
            dungeon[y][x] = '#';
        }
    }
}

void generate_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        int room_x = rand() % (MAX_WIDTH - ROOM_WIDTH - 1) + 1;
        int room_y = rand() % (MAX_HEIGHT - ROOM_HEIGHT - 1) + 1;

        for (int y = room_y; y < room_y + ROOM_HEIGHT; y++) {
            for (int x = room_x; x < room_x + ROOM_WIDTH; x++) {
                dungeon[y][x] = '.';
            }
        }
    }
}

void place_player() {
    player.pos.x = 1;
    player.pos.y = 1;
    dungeon[player.pos.y][player.pos.x] = '@';
}

void place_enemies() {
    enemy_count = rand() % 5 + 1; // Up to 5 enemies
    for (int i = 0; i < enemy_count; i++) {
        while (true) {
            int x = rand() % (MAX_WIDTH - 1) + 1;
            int y = rand() % (MAX_HEIGHT - 1) + 1;

            if (dungeon[y][x] == '.') {
                enemies[i] = (Entity){ {x, y}, 'E' };
                dungeon[y][x] = 'E';
                break;
            }
        }
    }
}

void print_dungeon() {
    for (int y = 0; y < MAX_HEIGHT; y++) {
        for (int x = 0; x < MAX_WIDTH; x++) {
            printf("%c", dungeon[y][x]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int new_x = player.pos.x + dx;
    int new_y = player.pos.y + dy;

    if (new_x >= 0 && new_x < MAX_WIDTH && new_y >= 0 && new_y < MAX_HEIGHT) {
        if (dungeon[new_y][new_x] != '#') {
            dungeon[player.pos.y][player.pos.x] = '.';
            player.pos.x = new_x;
            player.pos.y = new_y;
            dungeon[player.pos.y][player.pos.x] = '@';
        }
    }
}

void process_input(char input) {
    switch (input) {
        case 'w':
            move_player(0, -1);
            break;
        case 's':
            move_player(0, 1);
            break;
        case 'a':
            move_player(-1, 0);
            break;
        case 'd':
            move_player(1, 0);
            break;
        case 'q':
            exit(0);
            break;
        default:
            break;
    }
}

int main() {
    srand(time(NULL));
    initialize_dungeon();
    generate_rooms();
    place_player();
    place_enemies();

    while (true) {
        printf("\033[H\033[J"); // Clear the screen
        print_dungeon();
        printf("Use WASD to move, Q to quit.\n");
        char input = getchar();
        while (getchar() != '\n'); // Clear the input buffer
        process_input(input);
    }

    return 0;
}