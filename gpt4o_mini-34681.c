//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define PLAYER 'P'
#define WALL '#'
#define SPACE '.'
#define NUM_ROOMS 5
#define MAX_ROOM_SIZE 3

typedef struct {
    int x, y;
} Position;

char dungeon[HEIGHT][WIDTH];

void initializeDungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dungeon[i][j] = WALL;
        }
    }
}

void generateRoom(int startX, int startY, int roomWidth, int roomHeight) {
    for (int i = startY; i < startY + roomHeight; i++) {
        for (int j = startX; j < startX + roomWidth; j++) {
            if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH) {
                dungeon[i][j] = SPACE;
            }
        }
    }
}

void generateDungeon() {
    srand(time(NULL));
    for (int i = 0; i < NUM_ROOMS; i++) {
        int roomWidth = rand() % MAX_ROOM_SIZE + 1;
        int roomHeight = rand() % MAX_ROOM_SIZE + 1;
        int startX = rand() % (WIDTH - roomWidth);
        int startY = rand() % (HEIGHT - roomHeight);
        
        generateRoom(startX, startY, roomWidth, roomHeight);
    }
}

void printDungeon(Position playerPos) {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == playerPos.y && j == playerPos.x) {
                printf("%c", PLAYER);
            } else {
                printf("%c", dungeon[i][j]);
            }
        }
        printf("\n");
    }
}

int movePlayer(Position *playerPos, int dx, int dy) {
    int newX = playerPos->x + dx;
    int newY = playerPos->y + dy;
    
    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT && dungeon[newY][newX] == SPACE) {
        playerPos->x = newX;
        playerPos->y = newY;
        return 1; // Move successful
    }
    return 0; // Move failed
}

void getPlayerInput(char *input) {
    printf("Enter your move (WASD): ");
    scanf(" %c", input);
}

int main() {
    Position playerPos = {1, 1}; // starting position
    char input;

    initializeDungeon();
    generateDungeon();
    printDungeon(playerPos);
    
    while (1) {
        getPlayerInput(&input);
        switch (input) {
            case 'w': 
                movePlayer(&playerPos, 0, -1);
                break;
            case 's': 
                movePlayer(&playerPos, 0, 1);
                break;
            case 'a': 
                movePlayer(&playerPos, -1, 0);
                break;
            case 'd': 
                movePlayer(&playerPos, 1, 0);
                break;
            default:
                printf("Invalid move! Use WASD keys.\n");
                continue;
        }
        printDungeon(playerPos);
    }

    return 0;
}