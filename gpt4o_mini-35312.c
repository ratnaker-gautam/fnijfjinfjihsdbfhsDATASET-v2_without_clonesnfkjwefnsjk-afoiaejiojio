//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ROOMS 10
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6
#define PLAYER_SYMBOL '@'
#define EMPTY_SPACE '.'
#define WALL '#'

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y, width, height;
} Room;

Room rooms[MAX_ROOMS];
int num_rooms = 0;
char map[MAP_HEIGHT][MAP_WIDTH];

void clear_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = EMPTY_SPACE;
        }
    }
}

void generate_room(int x, int y, int width, int height) {
    for (int i = y; i < y + height; i++) {
        for (int j = x; j < x + width; j++) {
            map[i][j] = EMPTY_SPACE;
        }
    }
}

int check_room_overlap(int x, int y, int width, int height) {
    for (int i = y; i < y + height; i++) {
        for (int j = x; j < x + width; j++) {
            if (i < 0 || i >= MAP_HEIGHT || j < 0 || j >= MAP_WIDTH) return 1;
            if (map[i][j] != EMPTY_SPACE) return 1;
        }
    }
    return 0;
}

void create_dungeon() {
    srand(time(NULL));
    while (num_rooms < MAX_ROOMS) {
        int width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        int height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        int x = rand() % (MAP_WIDTH - width - 1);
        int y = rand() % (MAP_HEIGHT - height - 1);

        if (!check_room_overlap(x, y, width, height)) {
            generate_room(x, y, width, height);
            rooms[num_rooms++] = (Room){x, y, width, height};
        }
    }
}

void place_player(Player* player) {
    player->x = rand() % (MAP_WIDTH - 1);
    player->y = rand() % (MAP_HEIGHT - 1);
    while (map[player->y][player->x] != EMPTY_SPACE) {
        player->x = rand() % (MAP_WIDTH - 1);
        player->y = rand() % (MAP_HEIGHT - 1);
    }
    map[player->y][player->x] = PLAYER_SYMBOL;
}

void print_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void move_player(Player* player, int dx, int dy) {
    if (map[player->y + dy][player->x + dx] != WALL) {
        map[player->y][player->x] = EMPTY_SPACE;  // Clear the old position
        player->x += dx; 
        player->y += dy; 
        if (map[player->y][player->x] == EMPTY_SPACE) {
            map[player->y][player->x] = PLAYER_SYMBOL;  // Move to new position
        }
    }
}

void game_loop() {
    Player player;
    place_player(&player);

    char command;
    while (1) {
        print_map();
        printf("Use WASD to move, or Q to quit:\n");
        command = getchar();
        getchar();  // to consume newline character

        if (command == 'q' || command == 'Q') {
            break;
        } else if (command == 'w' || command == 'W') {
            move_player(&player, 0, -1);
        } else if (command == 's' || command == 'S') {
            move_player(&player, 0, 1);
        } else if (command == 'a' || command == 'A') {
            move_player(&player, -1, 0);
        } else if (command == 'd' || command == 'D') {
            move_player(&player, 1, 0);
        }
        sleep(1); 
    }
}

int main() {
    clear_map();
    create_dungeon();
    game_loop();

    return 0;
}