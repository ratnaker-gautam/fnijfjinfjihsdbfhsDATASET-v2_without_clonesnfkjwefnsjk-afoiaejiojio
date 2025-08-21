//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CITY_SIZE 100
#define WEATHER_TYPES 5

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    point location;
    int type;
    int intensity;
} weather_event;

int main() {
    srand(time(NULL));

    // Create the city
    char city[CITY_SIZE][CITY_SIZE];
    for (int i = 0; i < CITY_SIZE; i++) {
        for (int j = 0; j < CITY_SIZE; j++) {
            city[i][j] = '.';
        }
    }

    // Create the weather events
    weather_event events[100];
    for (int i = 0; i < 100; i++) {
        events[i].location.x = rand() % CITY_SIZE;
        events[i].location.y = rand() % CITY_SIZE;
        events[i].type = rand() % WEATHER_TYPES;
        events[i].intensity = rand() % 10;
    }

    // Simulate the weather
    for (int i = 0; i < 100; i++) {
        // Get the current weather event
        weather_event event = events[i];

        // Update the city based on the weather event
        switch (event.type) {
            case 0: // Rain
                for (int j = event.location.x - event.intensity; j <= event.location.x + event.intensity; j++) {
                    for (int k = event.location.y - event.intensity; k <= event.location.y + event.intensity; k++) {
                        if (j >= 0 && j < CITY_SIZE && k >= 0 && k < CITY_SIZE) {
                            city[j][k] = '~';
                        }
                    }
                }
                break;
            case 1: // Snow
                for (int j = event.location.x - event.intensity; j <= event.location.x + event.intensity; j++) {
                    for (int k = event.location.y - event.intensity; k <= event.location.y + event.intensity; k++) {
                        if (j >= 0 && j < CITY_SIZE && k >= 0 && k < CITY_SIZE) {
                            city[j][k] = '*';
                        }
                    }
                }
                break;
            case 2: // Wind
                for (int j = event.location.x - event.intensity; j <= event.location.x + event.intensity; j++) {
                    for (int k = event.location.y - event.intensity; k <= event.location.y + event.intensity; k++) {
                        if (j >= 0 && j < CITY_SIZE && k >= 0 && k < CITY_SIZE) {
                            city[j][k] = '|';
                        }
                    }
                }
                break;
            case 3: // Thunderstorm
                for (int j = event.location.x - event.intensity; j <= event.location.x + event.intensity; j++) {
                    for (int k = event.location.y - event.intensity; k <= event.location.y + event.intensity; k++) {
                        if (j >= 0 && j < CITY_SIZE && k >= 0 && k < CITY_SIZE) {
                            city[j][k] = '#';
                        }
                    }
                }
                break;
            case 4: // Sunny
                for (int j = event.location.x - event.intensity; j <= event.location.x + event.intensity; j++) {
                    for (int k = event.location.y - event.intensity; k <= event.location.y + event.intensity; k++) {
                        if (j >= 0 && j < CITY_SIZE && k >= 0 && k < CITY_SIZE) {
                            city[j][k] = ' ';
                        }
                    }
                }
                break;
        }
    }

    // Print the city
    for (int i = 0; i < CITY_SIZE; i++) {
        for (int j = 0; j < CITY_SIZE; j++) {
            printf("%c", city[i][j]);
        }
        printf("\n");
    }

    return 0;
}