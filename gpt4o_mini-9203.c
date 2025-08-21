//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_ENEMIES 5
#define MAX_ROOMS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    bool isAlive;
} Entity;

typedef struct {
    Position pos;
    int width, height;
} Room;

void initializeWorld(char world[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            world[y][x] = ' ';
        }
    }
}

void generateRooms(Room rooms[MAX_ROOMS], int roomCount) {
    for (int i = 0; i < roomCount; i++) {
        rooms[i].width = rand() % 4 + 3;  // room width between 3 and 6
        rooms[i].height = rand() % 4 + 3; // room height between 3 and 6
        rooms[i].pos.x = rand() % (WIDTH - rooms[i].width - 1) + 1;
        rooms[i].pos.y = rand() % (HEIGHT - rooms[i].height - 1) + 1;
    }
}

void carveRoom(char world[HEIGHT][WIDTH], Room room) {
    for (int y = 0; y < room.height; y++) {
        for (int x = 0; x < room.width; x++) {
            world[room.pos.y + y][room.pos.x + x] = '.';
        }
    }
}

void placeEnemies(char world[HEIGHT][WIDTH], Entity enemies[NUM_ENEMIES]) {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        do {
            enemies[i].pos.x = rand() % WIDTH;
            enemies[i].pos.y = rand() % HEIGHT;
        } while (world[enemies[i].pos.y][enemies[i].pos.x] != ' ');

        enemies[i].isAlive = true;
        world[enemies[i].pos.y][enemies[i].pos.x] = 'E';
    }
}

void printWorld(char world[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(world[y][x]);
        }
        putchar('\n');
    }
}

void inputHandler(char* command, Position* playerPos, char world[HEIGHT][WIDTH]) {
    if (command[0] == 'w' && playerPos->y > 0) {
        playerPos->y--;
    } else if (command[0] == 's' && playerPos->y < HEIGHT - 1) {
        playerPos->y++;
    } else if (command[0] == 'a' && playerPos->x > 0) {
        playerPos->x--;
    } else if (command[0] == 'd' && playerPos->x < WIDTH - 1) {
        playerPos->x++;
    }

    // check for enemy collision
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (world[playerPos->y][playerPos->x] == 'E') {
            printf("You encountered an enemy! Game Over.\n");
            exit(0);
        }
    }

    world[playerPos->y][playerPos->x] = '@'; // place player
}

int main() {
    srand(time(NULL));
    char world[HEIGHT][WIDTH];
    Room rooms[MAX_ROOMS];
    Entity enemies[NUM_ENEMIES];
    Position playerPos = {1, 1};

    initializeWorld(world);
    generateRooms(rooms, MAX_ROOMS);
    
    for (int i = 0; i < MAX_ROOMS; i++) {
        carveRoom(world, rooms[i]);
    }
    
    placeEnemies(world, enemies);
    world[playerPos.y][playerPos.x] = '@'; // place player

    while (true) {
        printWorld(world);
        printf("Enter your move (w/a/s/d): ");
        char command[2];
        fgets(command, sizeof(command), stdin);
        world[playerPos.y][playerPos.x] = ' '; // clear previous player position
        inputHandler(command, &playerPos, world);
    }

    return 0;
}