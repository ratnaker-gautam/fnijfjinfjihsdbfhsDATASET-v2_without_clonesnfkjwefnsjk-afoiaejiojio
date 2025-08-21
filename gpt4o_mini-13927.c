//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10
#define NUM_ROOMS 5

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y, width, height;
} Room;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Player player;

void initialize_dungeon() {
    for(int i = 0; i < DUNGEON_HEIGHT; i++) {
        for(int j = 0; j < DUNGEON_WIDTH; j++) {
            dungeon[i][j] = '#'; // Wall
        }
    }
}

void generate_room(Room *room) {
    room->width = rand() % 5 + 3;  // Random width between 3-7
    room->height = rand() % 4 + 3; // Random height between 3-6
    room->x = rand() % (DUNGEON_WIDTH - room->width - 1) + 1; // Random x
    room->y = rand() % (DUNGEON_HEIGHT - room->height - 1) + 1; // Random y

    for(int i = 0; i < room->height; i++) {
        for(int j = 0; j < room->width; j++) {
            dungeon[room->y + i][room->x + j] = '.'; // Floor
        }
    }
}

void place_player() {
    player.x = 1;
    player.y = 1;
    dungeon[player.y][player.x] = '@'; // Player symbol
}

void render_dungeon() {
    for(int i = 0; i < DUNGEON_HEIGHT; i++) {
        for(int j = 0; j < DUNGEON_WIDTH; j++) {
            putchar(dungeon[i][j]);
        }
        putchar('\n');
    }
}

void move_player(int dx, int dy) {
    int new_x = player.x + dx;
    int new_y = player.y + dy;

    if(dungeon[new_y][new_x] != '#') { // Check if the new position is not a wall
        dungeon[player.y][player.x] = '.'; // Clear previous position
        player.x = new_x;
        player.y = new_y;
        dungeon[player.y][player.x] = '@'; // Place player in new position
    }
}

int main() {
    srand(time(NULL));
    initialize_dungeon();

    // Generate rooms
    for(int i = 0; i < NUM_ROOMS; i++) {
        Room room;
        generate_room(&room);
    }

    place_player();
    char command;

    while(1) {
        render_dungeon();
        printf("Use WASD to move (q to quit): ");
        command = getchar();
        while(getchar() != '\n'); // Clear the input buffer

        if(command == 'q') {
            break;
        } else if(command == 'w') {
            move_player(0, -1);
        } else if(command == 's') {
            move_player(0, 1);
        } else if(command == 'a') {
            move_player(-1, 0);
        } else if(command == 'd') {
            move_player(1, 0);
        }

        printf("\033c"); // Clear screen for better rendering
    }

    return 0;
}