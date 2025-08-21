//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 5
#define MAX_ENEMIES 3

typedef struct {
    char name[50];
    int health;
    int attack;
} Enemy;

typedef struct {
    char name[50];
    int value;
} Item;

typedef struct {
    char description[100];
    int north;
    int south;
    int east;
    int west;
    Enemy enemy;
    Item item;
} Room;

void generateMaze(Room maze[MAX_ROOMS]) {
    int i, j;
    for (i = 0; i < MAX_ROOMS; i++) {
        maze[i].north = -1;
        maze[i].south = -1;
        maze[i].east = -1;
        maze[i].west = -1;
    }
    maze[0].north = 1;
    maze[0].south = 2;
    maze[0].east = 3;
    maze[0].west = 4;
    maze[1].north = 5;
    maze[1].south = 6;
    maze[1].east = 7;
    maze[1].west = 8;
    maze[2].north = 9;
    maze[2].south = 10;
    maze[2].east = 11;
    maze[2].west = 12;
    maze[3].north = 13;
    maze[3].south = 14;
    maze[3].east = 15;
    maze[3].west = 16;
    maze[4].north = 17;
    maze[4].south = 18;
    maze[4].east = 19;
    maze[4].west = 20;
}

void printMaze(Room maze[MAX_ROOMS]) {
    int i, j;
    for (i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: %s\n", i+1, maze[i].description);
        printf("North: %d\n", maze[i].north);
        printf("South: %d\n", maze[i].south);
        printf("East: %d\n", maze[i].east);
        printf("West: %d\n\n", maze[i].west);
    }
}

int main() {
    Room maze[MAX_ROOMS];
    generateMaze(maze);
    printMaze(maze);

    return 0;
}