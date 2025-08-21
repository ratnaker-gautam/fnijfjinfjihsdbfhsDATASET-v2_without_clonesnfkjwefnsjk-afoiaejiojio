//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 10
#define MAX_HEIGHT 10

typedef struct WeatherCell {
    int x;
    int y;
    char currentWeather;
} WeatherCell;

WeatherCell weatherCells[MAX_WIDTH][MAX_HEIGHT];

void initializeWeather() {
    for (int x = 0; x < MAX_WIDTH; x++) {
        for (int y = 0; y < MAX_HEIGHT; y++) {
            weatherCells[x][y].x = x;
            weatherCells[x][y].y = y;
            weatherCells[x][y].currentWeather = 'A';
        }
    }
}

void updateWeather() {
    time_t t = time(NULL);
    srand(t);

    for (int x = 0; x < MAX_WIDTH; x++) {
        for (int y = 0; y < MAX_HEIGHT; y++) {
            switch (weatherCells[x][y].currentWeather) {
                case 'A':
                    weatherCells[x][y].currentWeather = 'B';
                    break;
                case 'B':
                    weatherCells[x][y].currentWeather = 'C';
                    break;
                case 'C':
                    weatherCells[x][y].currentWeather = 'D';
                    break;
                case 'D':
                    weatherCells[x][y].currentWeather = 'E';
                    break;
                case 'E':
                    weatherCells[x][y].currentWeather = 'A';
                    break;
            }
        }
    }
}

void displayWeather() {
    for (int x = 0; x < MAX_WIDTH; x++) {
        for (int y = 0; y < MAX_HEIGHT; y++) {
            switch (weatherCells[x][y].currentWeather) {
                case 'A':
                    printf("SUN ");
                    break;
                case 'B':
                    printf("CLOUD ");
                    break;
                case 'C':
                    printf("RAIN ");
                    break;
                case 'D':
                    printf("SNOW ");
                    break;
                case 'E':
                    printf("THUNDERSTORMS ");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    initializeWeather();
    updateWeather();
    displayWeather();

    return 0;
}