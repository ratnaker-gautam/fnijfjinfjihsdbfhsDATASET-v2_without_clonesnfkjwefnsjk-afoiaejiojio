//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 60
#define HEIGHT 20
#define MIN_TEMP 0
#define MAX_TEMP 50
#define RAIN_THRESHOLD 30

typedef struct {
    int temperature;
    int precipitation;
} Weather;

void generate_weather(Weather* weather, int x, int y) {
    weather->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    weather->precipitation = rand() % 10 + 1;
}

void print_weather(Weather weather) {
    int temperature_symbol;

    if (weather.temperature < 10)
        temperature_symbol = '^';
    else if (weather.temperature < 20)
        temperature_symbol = '>';
    else if (weather.temperature < 30)
        temperature_symbol = '=';
    else
        temperature_symbol = '*';

    printf("%c%3d%c ", temperature_symbol, weather.temperature,
           weather.precipitation > RAIN_THRESHOLD ? 'R' : '.');
}

void simulate_weather(Weather weather[WIDTH][HEIGHT]) {
    int i, j, dx[4] = {-1, 0, 1, 1}, dy[4] = {-1, 0, 1, -1};

    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            generate_weather(&weather[j][i], j, i);
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            print_weather(weather[j][i]);

            for (int k = 0; k < 4; k++) {
                int nx = j + dx[k], ny = i + dy[k];

                if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                    weather[j][i].temperature += rand() % 5 - 2;
                    weather[j][i].precipitation += rand() % 5;

                    if (weather[nx][ny].precipitation > RAIN_THRESHOLD) {
                        weather[j][i].precipitation += 2;
                    }
                }
            }
        }
        putchar('\n');
    }
}

int main() {
    Weather weather[WIDTH][HEIGHT];

    simulate_weather(weather);

    return 0;
}