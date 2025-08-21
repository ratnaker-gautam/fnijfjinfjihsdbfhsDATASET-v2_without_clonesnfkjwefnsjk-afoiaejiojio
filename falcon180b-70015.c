//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_RAIN_LEVEL 10
#define MAX_CLOUD_LEVEL 10
#define MAX_WIND_LEVEL 10

typedef struct {
    char symbol;
    int level;
} Weather;

Weather rain = {'~', 0};
Weather cloud = {'☁', 0};
Weather wind = {'☂', 0};

void draw_weather(Weather *weather) {
    printf("%c ", weather->symbol);
    for (int i = 0; i < weather->level; i++) {
        printf("%c ", weather->symbol);
    }
}

void draw_sky(void) {
    printf("\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(" ");
        }
        printf("\n");
    }
}

void generate_weather(void) {
    srand(time(NULL));
    rain.level = rand() % MAX_RAIN_LEVEL;
    cloud.level = rand() % MAX_CLOUD_LEVEL;
    wind.level = rand() % MAX_WIND_LEVEL;
}

int main(void) {
    generate_weather();
    draw_sky();
    draw_weather(&rain);
    draw_weather(&cloud);
    draw_weather(&wind);
    return 0;
}