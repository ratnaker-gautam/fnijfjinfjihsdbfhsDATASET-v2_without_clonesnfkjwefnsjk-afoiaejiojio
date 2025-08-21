//Falcon2-11B DATASET v1.0 Category: Weather simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create arrays for day and night
    int day[6] = {0, 0, 0, 0, 0, 0};
    int night[6] = {0, 0, 0, 0, 0, 0};

    // Generate random weather conditions for each hour
    for (int i = 0; i < 6; i++) {
        int random_hour = rand() % 24;
        int random_condition = rand() % 4;

        if (random_hour >= 6 && random_hour < 18) {
            day[i] = random_condition;
        } else {
            night[i] = random_condition;
        }
    }

    // Print weather conditions for the day
    printf("Weather for the day:\n");
    for (int i = 0; i < 6; i++) {
        if (day[i] == 0) {
            printf("Clear sky\n");
        } else if (day[i] == 1) {
            printf("Cloudy\n");
        } else if (day[i] == 2) {
            printf("Light rain\n");
        } else if (day[i] == 3) {
            printf("Heavy rain\n");
        }
    }

    // Print weather conditions for the night
    printf("\nWeather for the night:\n");
    for (int i = 0; i < 6; i++) {
        if (night[i] == 0) {
            printf("Clear sky\n");
        } else if (night[i] == 1) {
            printf("Cloudy\n");
        } else if (night[i] == 2) {
            printf("Light rain\n");
        } else if (night[i] == 3) {
            printf("Heavy rain\n");
        }
    }

    return 0;
}