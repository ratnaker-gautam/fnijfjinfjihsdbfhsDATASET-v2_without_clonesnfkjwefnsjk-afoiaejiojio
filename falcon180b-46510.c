//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: ultraprecise
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAP_SIZE 50
#define MAP_ROOMS 20
#define MAP_ROOM_SIZE 10

typedef struct {
    int x,y;
} Point;

typedef struct {
    Point topLeft;
    Point bottomRight;
} Rect;

void generateMap(int map[MAP_SIZE][MAP_SIZE], int numRooms, int roomSize) {
    // Generate a random map with given number of rooms and room size
    int i,j;
    for(i=0;i<MAP_SIZE;i++) {
        for(j=0;j<MAP_SIZE;j++) {
            map[i][j] = rand() % 2;
        }
    }
    for(i=0;i<numRooms;i++) {
        Point roomTopLeft = {rand() % MAP_SIZE, rand() % MAP_SIZE};
        Point roomBottomRight = {roomTopLeft.x + roomSize - 1, roomTopLeft.y + roomSize - 1};
        for(j=roomTopLeft.x;j<=roomBottomRight.x;j++) {
            for(int k=roomTopLeft.y;k<=roomBottomRight.y;k++) {
                map[j][k] = 1;
            }
        }
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Generate a map with 20 rooms of size 10x10
    int map[MAP_SIZE][MAP_SIZE];
    generateMap(map, MAP_ROOMS, MAP_ROOM_SIZE);

    // Print the map
    for(int i=0;i<MAP_SIZE;i++) {
        for(int j=0;j<MAP_SIZE;j++) {
            if(map[i][j] == 0) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}