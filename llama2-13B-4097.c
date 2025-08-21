//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WX_WIDTH 80
#define WX_HEIGHT 24

typedef struct {
    int x;
    int y;
    int temperature;
    int humidity;
    int wind_speed;
} weather_data_t;

weather_data_t weather[WX_WIDTH][WX_HEIGHT];

void init_weather(void) {
    int i, j;

    for (i = 0; i < WX_WIDTH; i++) {
        for (j = 0; j < WX_HEIGHT; j++) {
            weather[i][j].temperature = (int)rand() % 20 - 10;
            weather[i][j].humidity = (int)rand() % 100;
            weather[i][j].wind_speed = (int)rand() % 10;
        }
    }
}

void update_weather(void) {
    int i, j;

    for (i = 0; i < WX_WIDTH; i++) {
        for (j = 0; j < WX_HEIGHT; j++) {
            weather[i][j].temperature += (int)rand() % 5 - 2;
            weather[i][j].humidity += (int)rand() % 5 - 2;
            weather[i][j].wind_speed += (int)rand() % 5 - 2;
        }
    }
}

void draw_weather(void) {
    int i, j;

    for (i = 0; i < WX_WIDTH; i++) {
        for (j = 0; j < WX_HEIGHT; j++) {
            printf("%c", weather[i][j].temperature > 15 ? '☀' : '❄');
            printf("  %d", weather[i][j].humidity);
            printf("  %d", weather[i][j].wind_speed);
            printf("\n");
        }
    }
}

int main(void) {
    srand(time(NULL));

    init_weather();

    for (int i = 0; i < 1000; i++) {
        update_weather();
        draw_weather();
    }

    return 0;
}