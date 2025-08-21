//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ROOMS 5

typedef struct {
    int x, y;
    int width, height;
} Room;

char dungeon[HEIGHT][WIDTH];

void initializeDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            dungeon[y][x] = '#'; // Fill with walls
        }
    }
}

void createRoom(Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            dungeon[y][x] = '.'; // Fill room with floor
        }
    }
}

int overlaps(Room room) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (room.x < WIDTH && room.y < HEIGHT) {
            if (room.x + room.width > WIDTH || room.y + room.height > HEIGHT) {
                return 1; // Room goes out of bounds
            }
        }
    }
    return 0;
}

void generateRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        Room room;
        room.width = rand() % 5 + 3; // Random width between 3 and 7
        room.height = rand() % 5 + 3; // Random height between 3 and 7
        room.x = rand() % (WIDTH - room.width - 1) + 1; // Random x position
        room.y = rand() % (HEIGHT - room.height - 1) + 1; // Random y position

        if (!overlaps(room)) {
            createRoom(room);
        }
    }
}

void printDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void placePlayer(int *playerX, int *playerY) {
    *playerX = 1;
    *playerY = 1; // Place player at a fixed starting position
    dungeon[*playerY][*playerX] = '@'; // Represent player with @
}

void movePlayer(int *playerX, int *playerY, char direction) {
    dungeon[*playerY][*playerX] = '.'; // Clear old position
    switch (direction) {
        case 'w': // Up
            if (*playerY > 0 && dungeon[*playerY - 1][*playerX] != '#') (*playerY)--;
            break;
        case 's': // Down
            if (*playerY < HEIGHT - 1 && dungeon[*playerY + 1][*playerX] != '#') (*playerY)++;
            break;
        case 'a': // Left
            if (*playerX > 0 && dungeon[*playerY][*playerX - 1] != '#') (*playerX)--;
            break;
        case 'd': // Right
            if (*playerX < WIDTH - 1 && dungeon[*playerY][*playerX + 1] != '#') (*playerX)++;
            break;
        default:
            break;
    }
    dungeon[*playerY][*playerX] = '@'; // New player position
}

int main() {
    srand(time(NULL));
    int playerX, playerY;
    char command;

    initializeDungeon();
    generateRooms();
    placePlayer(&playerX, &playerY);

    while (1) {
        system("clear"); // Clear the console
        printDungeon();
        printf("Use WASD to move. Press 'q' to quit.\n");
        command = getchar();
        getchar(); // Consume the newline character

        if (command == 'q') break;
        movePlayer(&playerX, &playerY, command);
    }

    return 0;
}