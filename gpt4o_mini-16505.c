//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define ROOM_SIZE 5
#define DUNGEON_SIZE 20

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int visited;
} Room;

char dungeon[DUNGEON_SIZE][DUNGEON_SIZE];
Room rooms[MAX_ROOMS];
int roomCount = 0;

void initializeDungeon() {
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            dungeon[i][j] = '#'; // Wall
        }
    }
}

void placeRoom(int roomIndex) {
    int startX = rand() % (DUNGEON_SIZE - ROOM_SIZE);
    int startY = rand() % (DUNGEON_SIZE - ROOM_SIZE);

    for (int i = 0; i < ROOM_SIZE; i++) {
        for (int j = 0; j < ROOM_SIZE; j++) {
            dungeon[startY + i][startX + j] = '.'; // Floor
        }
    }

    rooms[roomIndex].position.x = startX + ROOM_SIZE / 2;
    rooms[roomIndex].position.y = startY + ROOM_SIZE / 2;
    rooms[roomIndex].visited = 0;
}

void createDungeon() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        placeRoom(i);
        roomCount++;
    }
}

void printDungeon(Position playerPos) {
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            if (i == playerPos.y && j == playerPos.x) {
                printf("@"); // Player
            } else {
                printf("%c", dungeon[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initializeDungeon();
    createDungeon();

    Position playerPos = {DUNGEON_SIZE / 2, DUNGEON_SIZE / 2};
    dungeon[playerPos.y][playerPos.x] = '@'; // Set starting position of the player

    char input;
    while (1) {
        printDungeon(playerPos);

        printf("Move (W/A/S/D) or Quit (Q): ");
        scanf(" %c", &input);

        // Process player input
        if (input == 'W' || input == 'w') {
            if (playerPos.y > 0) playerPos.y--;
        } else if (input == 'A' || input == 'a') {
            if (playerPos.x > 0) playerPos.x--;
        } else if (input == 'S' || input == 's') {
            if (playerPos.y < DUNGEON_SIZE - 1) playerPos.y++;
        } else if (input == 'D' || input == 'd') {
            if (playerPos.x < DUNGEON_SIZE - 1) playerPos.x++;
        } else if (input == 'Q' || input == 'q') {
            break;
        }

        // Check if the player is on the floor
        if (dungeon[playerPos.y][playerPos.x] == '.') {
            dungeon[playerPos.y][playerPos.x] = '@'; // Update player position
        } else {
            printf("You hit a wall!\n");
            // Undo last movement
            if (input == 'W' || input == 'w') playerPos.y++;
            else if (input == 'A' || input == 'a') playerPos.x++;
            else if (input == 'S' || input == 's') playerPos.y--;
            else if (input == 'D' || input == 'd') playerPos.x--;
        }
    }

    printf("Thanks for playing!\n");
    return 0;
}