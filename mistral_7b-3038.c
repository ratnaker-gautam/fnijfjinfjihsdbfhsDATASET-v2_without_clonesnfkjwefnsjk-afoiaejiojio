//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define SIZE 80
#define WIDTH 40
#define HEIGHT 20
#define FILE_NAME "weather.txt"

typedef struct {
    int temperature;
    char sky_condition[20];
} Weather;

void simulate_weather(Weather weather[WIDTH][HEIGHT]);

int main() {
    Weather weather[WIDTH][HEIGHT];
    int i, j;

    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            weather[j][i].temperature = rand() % 30 + 10;
            strcpy(weather[j][i].sky_condition, "clear");
        }
    }

    simulate_weather(weather);

    // Print initial weather state
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%2d %s ", weather[j][i].temperature, weather[j][i].sky_condition);
        }
        printf("\n");
    }

    // Save initial weather state to file
    FILE *file = fopen(FILE_NAME, "w");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            fprintf(file, "%d %s ", weather[j][i].temperature, weather[j][i].sky_condition);
        }
        fprintf(file, "\n");
    }
    fclose(file);

    sleep(10); // Wait for 10 seconds before exiting

    return 0;
}

void simulate_weather(Weather weather[WIDTH][HEIGHT]) {
    int i, j;
    int random_event;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            random_event = rand() % 10;

            if (random_event < 3) { // 30% chance of rain
                strcpy(weather[j][i].sky_condition, "rainy");
                weather[j][i].temperature -= 5;
            }

            if (random_event > 6 && strcmp(weather[j][i].sky_condition, "rainy") != 0) { // 40% chance of sunshine
                weather[j][i].temperature += 5;
                strcpy(weather[j][i].sky_condition, "sunny");
            }

            if (random_event > 7 && strcmp(weather[j][i].sky_condition, "rainy") == 0) { // 30% chance of thunderstorm
                strcpy(weather[j][i].sky_condition, "thunderstorm");
                weather[j][i].temperature += 3;
            }

            if (random_event > 8 && strcmp(weather[j][i].sky_condition, "clear") == 0) { // 10% chance of fog
                strcpy(weather[j][i].sky_condition, "foggy");
                weather[j][i].temperature -= 2;
            }
        }
    }
}