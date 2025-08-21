//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ROOMS 10
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 7

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    bool alive;
} Player;

typedef struct {
    Point position;
    bool alive;
} Enemy;

typedef struct {
    Point top_left;
    Point bottom_right;
} Room;

char dungeon[HEIGHT][WIDTH];
Player player;
Enemy enemies[5];
int enemy_count = 0;

void initializeDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            dungeon[y][x] = '#'; // Wall
        }
    }
}

void carveRoom(Room *room) {
    for (int y = room->top_left.y; y <= room->bottom_right.y; y++) {
        for (int x = room->top_left.x; x <= room->bottom_right.x; x++) {
            dungeon[y][x] = '.'; // Floor
        }
    }
}

bool doesRoomOverlap(Room *new_room) {
    for (int i = 0; i < enemy_count; i++) {
        if (new_room->top_left.x <= enemies[i].position.x && 
            new_room->bottom_right.x >= enemies[i].position.x && 
            new_room->top_left.y <= enemies[i].position.y && 
            new_room->bottom_right.y >= enemies[i].position.y) {
            return true; // Overlapping with enemy
        }
    }
    return false;
}

Room generateRoom() {
    Room room;
    int width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    int height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    
    room.top_left.x = rand() % (WIDTH - width - 1) + 1;
    room.top_left.y = rand() % (HEIGHT - height - 1) + 1;
    room.bottom_right.x = room.top_left.x + width - 1;
    room.bottom_right.y = room.top_left.y + height - 1;
    
    return room;
}

void placePlayer() {
    player.position.x = rand() % (WIDTH - 2) + 1;
    player.position.y = rand() % (HEIGHT - 2) + 1;
    dungeon[player.position.y][player.position.x] = '@'; // Player
}

void spawnEnemies() {
    for (int i = 0; i < 5; i++) {
        enemies[i].alive = true;
        enemies[i].position.x = rand() % (WIDTH - 2) + 1;
        enemies[i].position.y = rand() % (HEIGHT - 2) + 1;
        dungeon[enemies[i].position.y][enemies[i].position.x] = 'E'; // Enemy
        enemy_count++;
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

void movePlayer(int dx, int dy) {
    int new_x = player.position.x + dx;
    int new_y = player.position.y + dy;
    if (dungeon[new_y][new_x] != '#') {
        dungeon[player.position.y][player.position.x] = '.'; // Clear current position
        player.position.x = new_x;
        player.position.y = new_y;
        dungeon[player.position.y][player.position.x] = '@'; // Move player
    }
}

int main() {
    srand(time(NULL));
    initializeDungeon();

    for (int i = 0; i < MAX_ROOMS; i++) {
        Room new_room = generateRoom();
        if (!doesRoomOverlap(&new_room)) {
            carveRoom(&new_room);
        }
    }

    placePlayer();
    spawnEnemies();
    printDungeon();

    char input;
    while (true) {
        printf("Enter WASD to move (q to quit): ");
        scanf(" %c", &input);
        if (input == 'q') {
            break;
        } else if (input == 'w') {
            movePlayer(0, -1);
        } else if (input == 'a') {
            movePlayer(-1, 0);
        } else if (input == 's') {
            movePlayer(0, 1);
        } else if (input == 'd') {
            movePlayer(1, 0);
        }
        printDungeon();
    }

    return 0;
}