//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define ROOM_SIZE 5
#define EMPTY_SPACE '.'
#define WALL '#'
#define PLAYER 'P'
#define EXIT 'E'

typedef struct {
    int x, y;
} Position;

typedef struct {
    char layout[ROOM_SIZE][ROOM_SIZE];
    Position playerPos;
    Position exitPos;
} Room;

void initializeRoom(Room *room) {
    for (int i = 0; i < ROOM_SIZE; i++) {
        for (int j = 0; j < ROOM_SIZE; j++) {
            room->layout[i][j] = EMPTY_SPACE;
        }
    }
    
    // Place walls
    for (int i = 0; i < ROOM_SIZE; i++) {
        room->layout[0][i] = WALL;
        room->layout[ROOM_SIZE - 1][i] = WALL;
        room->layout[i][0] = WALL;
        room->layout[i][ROOM_SIZE - 1] = WALL;
    }
    
    // Place exit
    room->exitPos.x = rand() % (ROOM_SIZE - 2) + 1;
    room->exitPos.y = rand() % (ROOM_SIZE - 2) + 1;
    room->layout[room->exitPos.y][room->exitPos.x] = EXIT;
    
    // Place player at a random position
    do {
        room->playerPos.x = rand() % (ROOM_SIZE - 2) + 1;
        room->playerPos.y = rand() % (ROOM_SIZE - 2) + 1;
    } while (room->layout[room->playerPos.y][room->playerPos.x] != EMPTY_SPACE);
    
    room->layout[room->playerPos.y][room->playerPos.x] = PLAYER;
}

void displayRoom(Room *room) {
    for (int i = 0; i < ROOM_SIZE; i++) {
        for (int j = 0; j < ROOM_SIZE; j++) {
            putchar(room->layout[i][j]);
        }
        putchar('\n');
    }
}

void movePlayer(Room *room, int dx, int dy) {
    int newX = room->playerPos.x + dx;
    int newY = room->playerPos.y + dy;
    
    if (newX >= 0 && newY >= 0 && newX < ROOM_SIZE && newY < ROOM_SIZE &&
        room->layout[newY][newX] != WALL) {
        
        room->layout[room->playerPos.y][room->playerPos.x] = EMPTY_SPACE;
        room->playerPos.x = newX;
        room->playerPos.y = newY;

        if (room->layout[newY][newX] == EXIT) {
            printf("You found the exit! Congratulations!\n");
            exit(0);
        }
        
        room->layout[room->playerPos.y][room->playerPos.x] = PLAYER;
    } else {
        printf("Can't move in that direction!\n");
    }
}

void processInput(Room *room) {
    char input;
    printf("Enter movement (w/a/s/d): ");
    scanf(" %c", &input);
    
    switch (input) {
        case 'w': movePlayer(room, 0, -1); break;
        case 'a': movePlayer(room, -1, 0); break;
        case 's': movePlayer(room, 0, 1); break;
        case 'd': movePlayer(room, 1, 0); break;
        default: printf("Invalid input! Use w/a/s/d.\n"); break;
    }
}

void generateRooms(Room rooms[], int count, int index) {
    if (index >= count) return;
    initializeRoom(&rooms[index]);
    generateRooms(rooms, count, index + 1);
}

int main() {
    srand(time(NULL));
    Room rooms[MAX_ROOMS];
    generateRooms(rooms, MAX_ROOMS, 0);

    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d:\n", i + 1);
        displayRoom(&rooms[i]);
        while (1) {
            processInput(&rooms[i]);
            displayRoom(&rooms[i]);
        }
    }
    
    return 0;
}