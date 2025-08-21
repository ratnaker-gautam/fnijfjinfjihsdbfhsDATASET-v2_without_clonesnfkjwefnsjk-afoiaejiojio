//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_ROOMS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
} Player;

typedef struct {
    int x, y, width, height;
} Room;

char dungeon[HEIGHT][WIDTH];
Player player;

void initializeDungeon() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            dungeon[i][j] = '#'; // wall
        }
    }
}

void generateRoom(Room *room) {
    room->width = rand() % 5 + 3;  // min width 3, max width 7
    room->height = rand() % 3 + 2; // min height 2, max height 4
    room->x = rand() % (WIDTH - room->width - 1) + 1; // place inside bounds
    room->y = rand() % (HEIGHT - room->height - 1) + 1; // place inside bounds

    for (int i = room->y; i < room->y + room->height; ++i) {
        for (int j = room->x; j < room->x + room->width; ++j) {
            dungeon[i][j] = '.'; // floor
        }
    }
}

void placePlayer() {
    player.pos.x = 1;
    player.pos.y = 1;
    dungeon[player.pos.y][player.pos.x] = '@'; // player character
}

void displayDungeon() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", dungeon[i][j]);
        }
        printf("\n");
    }
}

void movePlayer(int dx, int dy) {
    int newX = player.pos.x + dx;
    int newY = player.pos.y + dy;

    if (dungeon[newY][newX] != '#') {
        dungeon[player.pos.y][player.pos.x] = '.'; // empty the current position
        player.pos.x = newX;
        player.pos.y = newY;
        dungeon[player.pos.y][player.pos.x] = '@'; // place player in new position
    }
}

int main() {
    srand(time(NULL));
    initializeDungeon();

    Room rooms[NUM_ROOMS];
    for (int i = 0; i < NUM_ROOMS; ++i) {
        generateRoom(&rooms[i]);
    }

    placePlayer();
   
    char command;
    while (1) {
        displayDungeon();
        printf("Move (w/a/s/d) or Quit (q): ");
        command = getchar();
        getchar(); // consume newline
        if (command == 'q') break;

        switch (command) {
            case 'w': movePlayer(0, -1); break; // up
            case 'a': movePlayer(-1, 0); break; // left
            case 's': movePlayer(0, 1); break; // down
            case 'd': movePlayer(1, 0); break; // right
            default: break;
        }
        printf("\033[H\033[J"); // clear screen
    }
    return 0;
}