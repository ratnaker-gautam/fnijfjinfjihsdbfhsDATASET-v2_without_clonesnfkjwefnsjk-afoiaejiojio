//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DIMENSIONS 10
#define MAX_ALIENS 1000
#define MAX_TRIES 1000
#define MAX_DISTANCE 1000

struct Alien {
    int x;
    int y;
    int z;
};

struct Alien invasion[MAX_ALIENS];
int numAliens = 0;

void init() {
    srand(time(NULL));
    numAliens = rand() % MAX_ALIENS + 1;
    for(int i=0; i<numAliens; i++) {
        invasion[i].x = rand() % MAX_DISTANCE;
        invasion[i].y = rand() % MAX_DISTANCE;
        invasion[i].z = rand() % MAX_DISTANCE;
    }
}

int inRange(int x, int y, int z) {
    return (x >= 0 && x < MAX_DISTANCE &&
            y >= 0 && y < MAX_DISTANCE &&
            z >= 0 && z < MAX_DISTANCE);
}

int checkInvasion() {
    for(int i=0; i<numAliens; i++) {
        if(invasion[i].x == 0 && invasion[i].y == 0 && invasion[i].z == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    init();
    int tries = 0;
    while(tries < MAX_TRIES &&!checkInvasion()) {
        printf("Alien Invasion Probability after %d tries: %d%%\n", tries+1, (100 - (tries * 100 / MAX_TRIES)));
        fflush(stdout);
        tries++;
    }
    if(checkInvasion()) {
        printf("Alien Invasion Detected!\n");
    } else {
        printf("No Alien Invasion Detected.\n");
    }
    return 0;
}