//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define ROOM_SIZE 5
#define EMPTY '.'
#define PLAYER 'P'
#define ENEMY 'E'
#define TREASURE 'T'

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char map[ROOM_SIZE][ROOM_SIZE];
    Position player;
    Position treasure;
    Position enemy;
} Room;

void initializeRoom(Room *room) {
    for (int i = 0; i < ROOM_SIZE; i++) {
        for (int j = 0; j < ROOM_SIZE; j++) {
            room->map[i][j] = EMPTY;
        }
    }
    room->player.x = rand() % ROOM_SIZE;
    room->player.y = rand() % ROOM_SIZE;
    room->treasure.x = rand() % ROOM_SIZE;
    room->treasure.y = rand() % ROOM_SIZE;
    room->enemy.x = rand() % ROOM_SIZE;
    room->enemy.y = rand() % ROOM_SIZE;
    
    if (room->player.x == room->treasure.x && room->player.y == room->treasure.y) {
        room->treasure.x = (room->treasure.x + 1) % ROOM_SIZE;
        room->treasure.y = (room->treasure.y + 1) % ROOM_SIZE;
    }
    if (room->player.x == room->enemy.x && room->player.y == room->enemy.y) {
        room->enemy.x = (room->enemy.x + 1) % ROOM_SIZE;
        room->enemy.y = (room->enemy.y + 1) % ROOM_SIZE;
    }
}

void displayRoom(Room *room) {
    system("clear");
    printf("You are in a room located at (%d, %d)\n", room->player.x, room->player.y);
    for (int i = 0; i < ROOM_SIZE; i++) {
        for (int j = 0; j < ROOM_SIZE; j++) {
            if (i == room->player.x && j == room->player.y) {
                printf("%c ", PLAYER);
            } else if (i == room->enemy.x && j == room->enemy.y) {
                printf("%c ", ENEMY);
            } else if (i == room->treasure.x && j == room->treasure.y) {
                printf("%c ", TREASURE);
            } else {
                printf("%c ", room->map[i][j]);
            }
        }
        printf("\n");
    }
}

void movePlayer(Room *room, char direction) {
    int newX = room->player.x;
    int newY = room->player.y;

    switch (direction) {
        case 'w': newX--; break; // Move up
        case 'a': newY--; break; // Move left
        case 's': newX++; break; // Move down
        case 'd': newY++; break; // Move right
    }

    if (newX >= 0 && newX < ROOM_SIZE && newY >= 0 && newY < ROOM_SIZE) {
        room->player.x = newX;
        room->player.y = newY;
    }

    if (room->player.x == room->enemy.x && room->player.y == room->enemy.y) {
        printf("You encountered an enemy! Game Over!\n");
        exit(0);
    }

    if (room->player.x == room->treasure.x && room->player.y == room->treasure.y) {
        printf("You found the treasure! You win!\n");
        exit(0);
    }
}

int main() {
    srand(time(NULL));
    Room rooms[MAX_ROOMS];

    for (int i = 0; i < MAX_ROOMS; i++) {
        initializeRoom(&rooms[i]);
    }

    int currentRoom = 0;
    while (1) {
        displayRoom(&rooms[currentRoom]);

        char input;
        printf("Move (w/a/s/d): ");
        scanf(" %c", &input);

        movePlayer(&rooms[currentRoom], input);
    }

    return 0;
}