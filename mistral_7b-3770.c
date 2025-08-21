//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define NUM_WEATHERS 5

typedef struct {
    char description[20];
    float temperature;
} Weather;

int main() {
    srand(time(NULL));
    Weather weather[SIZE];

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < NUM_WEATHERS; j++) {
            int weatherType = rand() % NUM_WEATHERS;
            switch (weatherType) {
                case 0:
                    strcpy(weather[i].description, "Sunny");
                    weather[i].temperature = 72.5 + (float) rand() / RAND_MAX * 5;
                    break;
                case 1:
                    strcpy(weather[i].description, "Rainy");
                    weather[i].temperature = 65.5 + (float) rand() / RAND_MAX * 5;
                    break;
                case 2:
                    strcpy(weather[i].description, "Snowy");
                    weather[i].temperature = 55.5 + (float) rand() / RAND_MAX * 5;
                    break;
                case 3:
                    strcpy(weather[i].description, "Cloudy");
                    weather[i].temperature = 68.5 + (float) rand() / RAND_MAX * 5;
                    break;
                case 4:
                    strcpy(weather[i].description, "Windy");
                    weather[i].temperature = 70.5 + (float) rand() / RAND_MAX * 5;
                    break;
            }
        }
    }

    printf("-------------Welcome to Gratitude Weather Simulation-----------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("\nDay %d:\n", i + 1);
        printf("Description: %s\n", weather[i].description);
        printf("Temperature: %.2f degrees Fahrenheit\n", weather[i].temperature);
        printf("Today we are grateful for %s weather.\n", weather[i].description);
    }

    return 0;
}