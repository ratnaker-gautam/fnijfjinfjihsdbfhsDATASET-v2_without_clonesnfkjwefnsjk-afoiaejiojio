//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_ROOMS 5
#define ROOM_SIZE 3

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int width, height;
} Room;

char dungeon[HEIGHT][WIDTH];
Player player;

void initializeDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            dungeon[y][x] = '#'; // Set walls
        }
    }
}

void generateRooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        Room room;
        room.width = rand() % ROOM_SIZE + 2;
        room.height = rand() % ROOM_SIZE + 2;
        room.x = rand() % (WIDTH - room.width - 1) + 1;
        room.y = rand() % (HEIGHT - room.height - 1) + 1;

        for (int y = room.y; y < room.y + room.height; y++) {
            for (int x = room.x; x < room.x + room.width; x++) {
                dungeon[y][x] = '.'; // Create floor
            }
        }
    }
}

void placePlayer() {
    while (1) {
        int x = rand() % (WIDTH - 2) + 1;
        int y = rand() % (HEIGHT - 2) + 1;

        if (dungeon[y][x] == '.') {
            player.x = x;
            player.y = y;
            break;
        }
    }
}

void displayDungeon() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.x && y == player.y) {
                printf("@"); // Display player
            } else {
                printf("%c", dungeon[y][x]);
            }
        }
        printf("\n");
    }
}

void movePlayer(char direction) {
    int new_x = player.x;
    int new_y = player.y;

    if (direction == 'w') new_y--; // Up
    if (direction == 's') new_y++; // Down
    if (direction == 'a') new_x--; // Left
    if (direction == 'd') new_x++; // Right

    if (new_x > 0 && new_x < WIDTH - 1 && new_y > 0 && new_y < HEIGHT - 1 && dungeon[new_y][new_x] != '#') {
        player.x = new_x;
        player.y = new_y;
    }
}

int main() {
    srand(time(NULL));
    initializeDungeon();
    generateRooms();
    placePlayer();

    char command;
    while (1) {
        displayDungeon();
        printf("Move (w, a, s, d), Quit (q): ");
        command = getchar();
        while (getchar() != '\n'); // Clear input buffer

        if (command == 'q') break;
        movePlayer(command);
    }

    return 0;
}