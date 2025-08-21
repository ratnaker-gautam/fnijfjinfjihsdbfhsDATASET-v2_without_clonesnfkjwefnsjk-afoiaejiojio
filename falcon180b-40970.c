//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RANDOM_SEED (unsigned)time(NULL)

int main() {
    srand(RANDOM_SEED);

    // Initialize weather conditions
    int temperature = rand() % 31 + 1;
    int humidity = rand() % 101;
    int windSpeed = rand() % 21 + 1;
    int cloudCover = rand() % 101;

    // Print initial weather conditions
    printf("Initial weather conditions:\n");
    printf("Temperature: %d°C\n", temperature);
    printf("Humidity: %d%%\n", humidity);
    printf("Wind speed: %d km/h\n", windSpeed);
    printf("Cloud cover: %d%%\n", cloudCover);

    // Simulate weather changes
    int weatherChange = rand() % 4;

    switch (weatherChange) {
        case 0:
            // Temperature increase
            temperature += rand() % 6 + 1;
            printf("Temperature increased to %d°C.\n", temperature);
            break;
        case 1:
            // Temperature decrease
            temperature -= rand() % 6 + 1;
            printf("Temperature decreased to %d°C.\n", temperature);
            break;
        case 2:
            // Humidity increase
            humidity += rand() % 11 + 1;
            printf("Humidity increased to %d%%.\n", humidity);
            break;
        case 3:
            // Humidity decrease
            humidity -= rand() % 11 + 1;
            printf("Humidity decreased to %d%%.\n", humidity);
            break;
    }

    // Print final weather conditions
    printf("\nFinal weather conditions:\n");
    printf("Temperature: %d°C\n", temperature);
    printf("Humidity: %d%%\n", humidity);
    printf("Wind speed: %d km/h\n", windSpeed);
    printf("Cloud cover: %d%%\n", cloudCover);

    return 0;
}