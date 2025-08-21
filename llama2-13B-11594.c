//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: curious
// Weather Simulation: Curious Clouds and Whimsical Winds

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_CLOUDS 100
#define MAX_WIND_SPEED 10

// Cloud Struct
typedef struct {
    int x;
    int y;
    int size;
    int speed;
} Cloud;

// Wind Struct
typedef struct {
    int dir;
    int speed;
} Wind;

// Global Variables
Cloud clouds[MAX_CLOUDS];
Wind wind;

// Function Declarations
void initClouds(void);
void moveClouds(void);
void drawClouds(void);
void updateWind(void);

int main(void) {
    initClouds();
    while (1) {
        updateWind();
        moveClouds();
        drawClouds();
    }
    return 0;
}

// Function Definitions

void initClouds(void) {
    int i;
    for (i = 0; i < MAX_CLOUDS; i++) {
        clouds[i].x = rand() % 640;
        clouds[i].y = rand() % 480;
        clouds[i].size = rand() % 10 + 1;
        clouds[i].speed = rand() % 2 + 1;
    }
}

void moveClouds(void) {
    int i;
    for (i = 0; i < MAX_CLOUDS; i++) {
        clouds[i].x += clouds[i].speed;
        if (clouds[i].x > 640) {
            clouds[i].x = 0;
        }
    }
}

void drawClouds(void) {
    int i;
    for (i = 0; i < MAX_CLOUDS; i++) {
        printf("|");
        for (int j = 0; j < clouds[i].size; j++) {
            printf(" /_\\");
        }
        printf("|\n");
    }
}

void updateWind(void) {
    wind.dir = (rand() % 8) % 4;
    wind.speed = rand() % 2 + 1;
}