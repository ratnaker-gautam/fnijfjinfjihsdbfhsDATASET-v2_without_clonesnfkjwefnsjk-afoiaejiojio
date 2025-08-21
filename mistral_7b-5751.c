//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: ephemeral
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define WIDTH 60
#define HEIGHT 20

typedef struct {
    int x, y;
} Vector2;

typedef struct {
    float temperature;
    int precipitation;
} Weather;

Weather weather[WIDTH][HEIGHT];

void InitWeather() {
    srand(time(NULL));
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            weather[x][y].temperature = (rand() % 10 + 5) * 0.1f;
            weather[x][y].precipitation = rand() % 5;
        }
    }
}

void PrintWeather() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%3.1f°C%c", weather[x][y].temperature, x == WIDTH - 1 && y == HEIGHT - 1 ? '\n' : ' ');
        }
        printf("\n");
    }
}

void UpdateWeather(int x, int y) {
    Vector2 direction = {1, 0};
    float temperatureChange = 0.05f;

    for (int i = 0; i < 4; i++) {
        int newX = x + direction.x;
        int newY = y + direction.y;

        if (newX < 0 || newX >= WIDTH || newY < 0 || newY >= HEIGHT) continue;

        float tempDiff = abs(weather[x][y].temperature - weather[newX][newY].temperature);
        if (tempDiff > 1.0f) temperatureChange = -signbit(tempDiff) * sqrtf(tempDiff);

        direction.x = -direction.y;
        direction.y = -direction.x;
    }

    weather[x][y].temperature += temperatureChange;
}

void Main() {
    InitWeather();

    for (int iter = 0; iter < 10; iter++) {
        for (int x = 0; x < WIDTH; x++) {
            for (int y = 0; y < HEIGHT; y++) {
                UpdateWeather(x, y);
            }
        }
    }

    PrintWeather();
}

int main() {
    Main();
    return 0;
}