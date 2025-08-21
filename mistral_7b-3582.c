//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25
#define NUM_WEATHERS 4

typedef struct Weather {
    int x, y;
    char symbol;
    float temperature;
    int wind_speed;
} Weather;

Weather weather_types[NUM_WEATHERS] = {
    {10, 10, 'S', 25.5, 5},
    {20, 20, 'R', 30.1, 10},
    {30, 30, 'C', 15.6, 15},
    {40, 40, 'T', 10.2, 20}
};

char map[WIDTH][HEIGHT];
Weather current_weather;

void print_map() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            putchar(map[j][i]);
        }
        putchar('\n');
    }
}

void generate_weather(int x, int y) {
    int i;
    float random = rand() / (float) RAND_MAX;
    current_weather = weather_types[0];
    for (i = 0; i < NUM_WEATHERS; i++) {
        if (random < weather_types[i].temperature / 10.0) {
            current_weather = weather_types[i];
            break;
        }
    }
    current_weather.x = x;
    current_weather.y = y;
}

void move_weather() {
    int dx[] = {1, -1, 0, 0};
    int dy[] = {0, 0, 1, -1};
    int direction = rand() % 4;
    current_weather.x += dx[direction];
    current_weather.y += dy[direction];

    if (current_weather.x < 0 || current_weather.x >= WIDTH || current_weather.y < 0 || current_weather.y >= HEIGHT) {
        generate_weather(WIDTH / 2, HEIGHT / 2);
    } else {
        map[current_weather.x][current_weather.y] = current_weather.symbol;
    }
}

void update_weather() {
    float temperature = current_weather.temperature;
    int wind_speed = current_weather.wind_speed;

    if (wind_speed > 10) {
        temperature -= 0.5;
    } else if (wind_speed < -10) {
        temperature += 0.5;
    }

    current_weather.temperature = temperature;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[j][i] = ' ';
        }
    }

    generate_weather(WIDTH / 2, HEIGHT / 2);

    while (1) {
        move_weather();
        update_weather();
        print_map();
        sleep(1);
    }

    return 0;
}