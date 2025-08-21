//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLOUDS 20
#define MAX_RAINDROPS 1000

typedef struct {
    int x, y;
    int speedX, speedY;
    int size;
} Cloud;

typedef struct {
    int x, y;
    int speedX;
} Raindrop;

Cloud clouds[MAX_CLOUDS];
Raindrop raindrops[MAX_RAINDROPS];

int cloudCount = 0;
int raindropCount = 0;

void initClouds() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CLOUDS; i++) {
        clouds[i].x = rand() % 800 + 1;
        clouds[i].y = rand() % 600 + 1;
        clouds[i].speedX = rand() % 5 - 2;
        clouds[i].size = rand() % 3 + 2;
    }
}

void initRaindrops() {
    for (int i = 0; i < MAX_RAINDROPS; i++) {
        raindrops[i].x = 0;
        raindrops[i].y = 0;
        raindrops[i].speedX = 0;
    }
}

void drawCloud(Cloud cloud) {
    int x = cloud.x;
    int y = cloud.y;
    int size = cloud.size;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if ((i + j) % 2 == 0) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

void drawRaindrop(Raindrop raindrop) {
    int x = raindrop.x;
    int y = raindrop.y;

    printf("*");
}

int main() {
    initClouds();
    initRaindrops();

    while (1) {
        system("clear");

        for (int i = 0; i < cloudCount; i++) {
            Cloud cloud = clouds[i];
            drawCloud(cloud);
        }

        for (int i = 0; i < raindropCount; i++) {
            Raindrop raindrop = raindrops[i];
            drawRaindrop(raindrop);
            raindrop.y += raindrop.speedX;

            if (raindrop.y > 600) {
                raindropCount--;
                i--;
            }
        }

        for (int i = 0; i < cloudCount; i++) {
            Cloud cloud = clouds[i];
            cloud.x += cloud.speedX;

            if (cloud.x > 800) {
                cloud.x = 1;
                cloud.y = rand() % 600 + 1;
                cloud.speedX = rand() % 5 - 2;
            }

            if (cloud.x < 1) {
                cloud.x = 800;
            }
        }

        usleep(100000);
    }

    return 0;
}