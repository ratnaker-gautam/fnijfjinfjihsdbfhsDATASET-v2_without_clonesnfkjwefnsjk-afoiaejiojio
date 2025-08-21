//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_ROOMS 5
#define ROOM_WIDTH 5
#define ROOM_HEIGHT 3

char map[MAP_HEIGHT][MAP_WIDTH];

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    int x;
    int y;
} Room;

void initializeMap() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = '#'; // Default wall
        }
    }
}

void createRoom(Room room) {
    for (int i = 0; i < ROOM_HEIGHT; i++) {
        for (int j = 0; j < ROOM_WIDTH; j++) {
            if (room.x + j < MAP_WIDTH && room.y + i < MAP_HEIGHT) {
                map[room.y + i][room.x + j] = '.'; // Empty space
            }
        }
    }
}

void generateRooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        Room room;
        room.x = rand() % (MAP_WIDTH - ROOM_WIDTH - 1);
        room.y = rand() % (MAP_HEIGHT - ROOM_HEIGHT - 1);
        createRoom(room);
    }
}

void displayMap(Player player) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("@"); // Player symbol
            } else {
                printf("%c", map[i][j]);
            }
        }
        printf("\n");
    }
}

void movePlayer(Player* player, char input) {
    int newX = player->x;
    int newY = player->y;

    if (input == 'w') newY--; // Move up
    else if (input == 's') newY++; // Move down
    else if (input == 'a') newX--; // Move left
    else if (input == 'd') newX++; // Move right

    // Check boundaries and walls
    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT && map[newY][newX] == '.') {
        player->x = newX;
        player->y = newY;
    }
}

int main() {
    srand(time(NULL));
    initializeMap();
    generateRooms();

    Player player = {1, 1}; // Start position
    map[player.y][player.x] = '.'; // Make it empty space for player start

    char input;
    while (1) {
        displayMap(player);
        printf("Enter command (w/a/s/d to move, q to quit): ");
        scanf(" %c", &input);

        if (input == 'q') {
            break; // Exit the game
        } else {
            movePlayer(&player, input);
        }
    }

    printf("Thanks for playing!\n");
    return 0;
}