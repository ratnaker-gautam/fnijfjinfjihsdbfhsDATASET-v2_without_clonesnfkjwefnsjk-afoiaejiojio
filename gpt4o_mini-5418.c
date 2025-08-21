//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DUNGEON_WIDTH 10
#define DUNGEON_HEIGHT 10
#define NUM_ROOMS 5
#define ROOM_MAX_SIZE 3
#define ROOM_MIN_SIZE 2

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    int width, height;
} Room;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Room rooms[NUM_ROOMS];
int player_x = 1, player_y = 1;

void initialize_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            dungeon[y][x] = '#';  // Wall by default
        }
    }
}

void create_room(Room *room) {
    int w = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    int h = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room->width = w;
    room->height = h;
    room->position.x = rand() % (DUNGEON_WIDTH - w - 2) + 1;
    room->position.y = rand() % (DUNGEON_HEIGHT - h - 2) + 1;
    
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            dungeon[room->position.y + y][room->position.x + x] = '.';  // Floor
        }
    }
}

void generate_dungeon() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        create_room(&rooms[i]);
    }
}

void display_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            if (x == player_x && y == player_y)
                printf("@");  // Player representation
            else
                printf("%c", dungeon[y][x]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int new_x = player_x + dx;
    int new_y = player_y + dy;
    
    if (new_x >= 0 && new_x < DUNGEON_WIDTH && new_y >= 0 && new_y < DUNGEON_HEIGHT) {
        if (dungeon[new_y][new_x] != '#') {  // Check for wall
            player_x = new_x;
            player_y = new_y;
        }
    }
}

int main() {
    srand(time(NULL));

    initialize_dungeon();
    generate_dungeon();
    dungeon[player_y][player_x] = '@';  // Place player in dungeon

    char command;
    while (1) {
        display_dungeon();
        printf("Enter your move (w/a/s/d): ");
        scanf(" %c", &command);

        switch(command) {
            case 'w': move_player(0, -1); break; // up
            case 's': move_player(0, 1); break; // down
            case 'a': move_player(-1, 0); break; // left
            case 'd': move_player(1, 0); break; // right
            case 'q': return 0; // quit
            default: printf("Invalid command!\n");
        }
    }

    return 0;
}