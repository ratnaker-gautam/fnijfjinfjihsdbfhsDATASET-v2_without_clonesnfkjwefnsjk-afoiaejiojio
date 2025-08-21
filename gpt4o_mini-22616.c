//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 5

typedef struct {
    int x, y, width, height;
} Room;

char dungeon[HEIGHT][WIDTH];

void initialize_dungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            dungeon[y][x] = '#'; // Wall
        }
    }
}

void create_room(Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            dungeon[y][x] = '.'; // Floor
        }
    }
}

void place_rooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        Room room;
        room.width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        room.height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        room.x = rand() % (WIDTH - room.width - 1) + 1;
        room.y = rand() % (HEIGHT - room.height - 1) + 1;

        create_room(room);
    }
}

void display_dungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    initialize_dungeon();
    place_rooms();
    
    // Player's initial position
    int playerX = 1, playerY = 1;

    // Simple game loop
    while (1) {
        system("clear"); // Clear the screen
        dungeon[playerY][playerX] = '@'; // Place the player
        display_dungeon();

        dungeon[playerY][playerX] = '.'; // Clear the player's old position

        char move;
        printf("Move (WASD): ");
        move = getchar();
        getchar(); // To consume the newline

        if (move == 'w' && playerY > 0 && dungeon[playerY - 1][playerX] != '#') playerY--;
        else if (move == 's' && playerY < HEIGHT - 1 && dungeon[playerY + 1][playerX] != '#') playerY++;
        else if (move == 'a' && playerX > 0 && dungeon[playerY][playerX - 1] != '#') playerX--;
        else if (move == 'd' && playerX < WIDTH - 1 && dungeon[playerY][playerX + 1] != '#') playerX--;
        else if (move == 'q') break; // Quit the game
    }

    return 0;
}