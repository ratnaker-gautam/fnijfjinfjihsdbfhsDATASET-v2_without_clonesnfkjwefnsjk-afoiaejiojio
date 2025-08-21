//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x;
    int y;
    int temperature;
} weather_data;

weather_data weather[HEIGHT][WIDTH];

void init_weather(void);
void update_weather(void);
void draw_weather(void);

int main(void) {
    init_weather();
    update_weather();
    draw_weather();
    return 0;
}

void init_weather(void) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            weather[i][j].x = j * 10;
            weather[i][j].y = i * 10;
            weather[i][j].temperature = (rand() % 10) + 20;
        }
    }
}

void update_weather(void) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (weather[i][j].temperature > 25) {
                weather[i][j].temperature -= 2;
            } else if (weather[i][j].temperature < 10) {
                weather[i][j].temperature += 2;
            }
        }
    }
}

void draw_weather(void) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d, %d: %d\n", weather[i][j].x, weather[i][j].y, weather[i][j].temperature);
        }
    }
}