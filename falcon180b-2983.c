//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLOUDS 100

// Cloud structure
typedef struct {
    int x;
    int y;
    int size;
} Cloud;

// Function prototypes
void initClouds(Cloud clouds[]);
void drawClouds(Cloud clouds[], int numClouds);
int getRandomInt(int min, int max);
int getRandomCloudSize();
int getRandomCloudPosition();

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    Cloud clouds[MAX_CLOUDS];
    initClouds(clouds);

    int numClouds = 0;
    while (numClouds < MAX_CLOUDS) {
        int x = getRandomInt(0, 100);
        int y = getRandomInt(0, 100);
        if (isInsideScreen(x, y)) {
            clouds[numClouds].x = x;
            clouds[numClouds].y = y;
            clouds[numClouds].size = getRandomCloudSize();
            numClouds++;
        }
    }

    drawClouds(clouds, numClouds);

    return 0;
}

void initClouds(Cloud clouds[]) {
    for (int i = 0; i < MAX_CLOUDS; i++) {
        clouds[i].x = -1;
        clouds[i].y = -1;
        clouds[i].size = 0;
    }
}

void drawClouds(Cloud clouds[], int numClouds) {
    for (int i = 0; i < numClouds; i++) {
        int x = clouds[i].x;
        int y = clouds[i].y;
        int size = clouds[i].size;

        for (int j = 0; j < size; j++) {
            if (j == 0 || j == size - 1) {
                printf("*");
            } else if (j % 2 == 0) {
                printf("-");
            } else {
                printf("*");
            }
        }

        printf("\n");
    }
}

int getRandomInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int getRandomCloudSize() {
    return getRandomInt(1, 5);
}

int getRandomCloudPosition() {
    return getRandomInt(0, 99);
}

int isInsideScreen(int x, int y) {
    return x >= 0 && x < 100 && y >= 0 && y < 100;
}