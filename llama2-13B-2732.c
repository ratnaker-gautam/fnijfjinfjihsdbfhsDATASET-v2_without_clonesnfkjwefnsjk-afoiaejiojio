//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WX_MAX 100
#define WY_MAX 100

typedef struct {
    int x;
    int y;
    int speedX;
    int speedY;
} WeatherElement;

WeatherElement weather[WX_MAX][WY_MAX];
int numWeatherElements = 0;

void initWeather(void);
void updateWeather(void);
void drawWeather(void);

int main(void) {
    initWeather();
    while (1) {
        updateWeather();
        drawWeather();
    }
    return 0;
}

void initWeather(void) {
    int i, j;

    for (i = 0; i < WX_MAX; i++) {
        for (j = 0; j < WY_MAX; j++) {
            WeatherElement *weather_element = &weather[i][j];

            weather_element->x = i * 10;
            weather_element->y = j * 10;
            weather_element->speedX = (rand() % 2) ? 1 : -1;
            weather_element->speedY = (rand() % 2) ? 1 : -1;

            numWeatherElements++;
        }
    }
}

void updateWeather(void) {
    int i, j;

    for (i = 0; i < WX_MAX; i++) {
        for (j = 0; j < WY_MAX; j++) {
            WeatherElement *weather_element = &weather[i][j];

            weather_element->x += weather_element->speedX;
            weather_element->y += weather_element->speedY;

            if (weather_element->x < 0 || weather_element->x >= WX_MAX ||
                weather_element->y < 0 || weather_element->y >= WY_MAX) {
                weather_element->speedX = -weather_element->speedX;
            }
        }
    }
}

void drawWeather(void) {
    int i, j;

    for (i = 0; i < WX_MAX; i++) {
        for (j = 0; j < WY_MAX; j++) {
            WeatherElement *weather_element = &weather[i][j];

            printf("Weather Element at (%d, %d): speedX = %d, speedY = %d\n",
                   weather_element->x, weather_element->y,
                   weather_element->speedX, weather_element->speedY);
        }
    }
}