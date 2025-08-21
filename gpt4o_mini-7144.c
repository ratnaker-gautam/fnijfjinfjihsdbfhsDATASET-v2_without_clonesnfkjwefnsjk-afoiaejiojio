//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int health;
} Player;

typedef struct {
    Position position;
    int health;
} Enemy;

typedef struct {
    int x, y, width, height;
} Room;

char map[MAP_HEIGHT][MAP_WIDTH];
Player player;
Enemy enemies[10];
int enemyCount;

void initializeMap() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = '#'; // Wall
        }
    }
}

void createRoom(Room room) {
    for (int i = room.y; i < room.y + room.height; i++) {
        for (int j = room.x; j < room.x + room.width; j++) {
            map[i][j] = '.'; // Floor
        }
    }
}

int checkRoomCollision(Room room) {
    for (int i = room.y; i < room.y + room.height; i++) {
        for (int j = room.x; j < room.x + room.width; j++) {
            if (map[i][j] != '#') return 1; // Collision
        }
    }
    return 0; // No collision
}

Room generateRandomRoom() {
    Room room;
    room.width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room.height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room.x = rand() % (MAP_WIDTH - room.width - 1);
    room.y = rand() % (MAP_HEIGHT - room.height - 1);
    return room;
}

void generateDungeons() {
    int roomsCreated = 0;
    while (roomsCreated < MAX_ROOMS) {
        Room room = generateRandomRoom();
        if (!checkRoomCollision(room)) {
            createRoom(room);
            roomsCreated++;
            
            // Spawn Enemy
            enemies[enemyCount].position.x = room.x + rand() % room.width;
            enemies[enemyCount].position.y = room.y + rand() % room.height;
            enemies[enemyCount].health = 10; // for example
            enemyCount++;
        }
    }
}

void placePlayer() {
    player.position.x = 1;
    player.position.y = 1;
    player.health = 20;
}

void printMap() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == player.position.y && j == player.position.x) {
                printf("@"); // Player
            } else {
                printf("%c", map[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    initializeMap();
    generateDungeons();
    placePlayer();
    
    while (1) {
        printMap();
        printf("Player Health: %d\n", player.health);
        printf("Command (w/a/s/d to move, q to quit): ");
        char command;
        scanf(" %c", &command);
        
        int newX = player.position.x;
        int newY = player.position.y;
        
        switch (command) {
            case 'w': newY--; break; // Move Up
            case 's': newY++; break; // Move Down
            case 'a': newX--; break; // Move Left
            case 'd': newX++; break; // Move Right
            case 'q': return 0; // Quit
            default: continue; // Invalid command
        }
        
        if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT && map[newY][newX] != '#') {
            player.position.x = newX;
            player.position.y = newY;
            
            for (int i = 0; i < enemyCount; i++) {
                if (enemies[i].position.x == player.position.x && enemies[i].position.y == player.position.y) {
                    // Encounter
                    printf("An enemy attacks you!\n");
                    player.health -= 5; // Simple combat mechanism
                    if (player.health <= 0) {
                        printf("Game Over!\n");
                        return 0;
                    }
                }
            }
        }
    }
    
    return 0;
}