//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLOUDS 10
#define MAX_RAIN 100
#define MAX_SUNSHINE 100

typedef struct {
    int x, y;
    char symbol;
    int intensity; // Used for clouds
} Cloud;

typedef struct {
    int x, y;
    char symbol;
    int intensity; // Used for rain
} Rain;

typedef struct {
    int x, y;
    char symbol;
    int intensity; // Used for sunshine
} Sunshine;

void drawSky(Cloud clouds[], Rain rains[], Sunshine sun, int cloudCount, int rainCount) {
    char sky[20][40];
    // Initialize the sky with a blank canvas
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 40; j++) {
            sky[i][j] = ' ';
        }
    }

    // Place clouds in the sky
    for (int i = 0; i < cloudCount; i++) {
        if (clouds[i].intensity > 0) {
            sky[clouds[i].y][clouds[i].x] = clouds[i].symbol;
        }
    }

    // Place rain in the sky
    for (int i = 0; i < rainCount; i++) {
        if (rains[i].intensity > 0) {
            sky[rains[i].y][rains[i].x] = rains[i].symbol;
        }
    }

    // Place sunshine in the sky
    if (sun.intensity > 0) {
        sky[sun.y][sun.x] = sun.symbol;
    }

    // Render the sky to the console
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 40; j++) {
            printf("%c", sky[i][j]);
        }
        printf("\n");
    }
}

void generateWeather(Cloud clouds[], Rain rains[], Sunshine *sun, int *cloudCount, int *rainCount) {
    *cloudCount = rand() % MAX_CLOUDS;
    for (int i = 0; i < *cloudCount; i++) {
        clouds[i].x = rand() % 40;
        clouds[i].y = rand() % 10; // Clouds will float at the top
        clouds[i].symbol = '*';
        clouds[i].intensity = rand() % 5 + 1;
    }

    *rainCount = rand() % MAX_RAIN;
    for (int i = 0; i < *rainCount; i++) {
        rains[i].x = rand() % 40;
        rains[i].y = rand() % 20; // Rain falls down the full height
        rains[i].symbol = '|';
        rains[i].intensity = rand() % 3 + 1;
    }

    sun->x = 20; // Sun always in the center
    sun->y = 0;  // Sun always at the top
    sun->symbol = 'O';
    sun->intensity = rand() % 10 + 1;
}

int main() {
    srand(time(NULL));

    Cloud clouds[MAX_CLOUDS];
    Rain rains[MAX_RAIN];
    Sunshine sun;

    int cloudCount, rainCount;

    printf("Welcome to the Creative Weather Simulator!\n");
    printf("Press Ctrl+C to exit the simulation.\n");
    
    while (1) {
        system("clear"); // Clear the screen
        generateWeather(clouds, rains, &sun, &cloudCount, &rainCount);
        drawSky(clouds, rains, sun, cloudCount, rainCount);
        
        // Simulating weather changes
        sleep(2); // Wait for 2 seconds for the next simulation
    }

    return 0;
}