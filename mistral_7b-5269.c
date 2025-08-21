//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 100
#define MIN_TEMP -50
#define MAX_TEMP 50
#define RAIN_THRESHOLD 20
#define WIND_THRESHOLD 10

typedef struct {
    float temperature;
    float rainfall;
    float wind_speed;
} Weather;

void initialize_weather(Weather* weather) {
    weather->temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
    weather->rainfall = 0.0;
    weather->wind_speed = 0.0;
}

void update_weather(Weather* weather, int x, int y) {
    float random_number = (float) rand() / RAND_MAX;

    // Simulate temperature change based on location
    if (x < SIZE / 2 && y < SIZE / 2) {
        weather->temperature += random_number * 0.5;
    } else if (x > SIZE / 2 && y < SIZE / 2) {
        weather->temperature -= random_number * 0.5;
    } else if (x < SIZE / 2 && y > SIZE / 2) {
        weather->temperature -= random_number * 0.3;
    } else {
        weather->temperature += random_number * 0.3;
    }

    // Simulate rainfall
    if (random_number < 0.1) {
        weather->rainfall += RAIN_THRESHOLD;
    }

    // Simulate wind speed
    if (sqrt(pow(rand() % 10 + 1, 2) + pow(rand() % 10 + 1, 2)) > WIND_THRESHOLD) {
        weather->wind_speed = sqrt(pow(rand() % 10 + 1, 2) + pow(rand() % 10 + 1, 2));
    }
}

int main() {
    srand(time(NULL));

    Weather weather[SIZE][SIZE];

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            initialize_weather(&weather[i][j]);
            update_weather(&weather[i][j], i, j);
            printf("(%d, %d): T=%.2f°C, R=%.2fmm, W=%.2fm/s\n", i, j, weather[i][j].temperature, weather[i][j].rainfall, weather[i][j].wind_speed);
        }
    }

    return 0;
}