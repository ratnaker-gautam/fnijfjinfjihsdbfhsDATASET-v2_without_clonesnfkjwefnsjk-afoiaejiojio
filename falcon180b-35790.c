//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5
#define MAX_TEMP 100
#define MIN_TEMP -50

struct city {
    char name[20];
    int temperature;
};

int main() {
    struct city cities[NUM_CITIES];
    int i, j;
    FILE *fp;

    // Initialize random seed
    srand(time(NULL));

    // Generate random city names
    for (i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
    }

    // Set initial temperatures
    for (i = 0; i < NUM_CITIES; i++) {
        cities[i].temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    }

    // Print initial weather conditions
    printf("Initial weather conditions:\n");
    for (i = 0; i < NUM_CITIES; i++) {
        printf("City %s: %d degrees Celsius\n", cities[i].name, cities[i].temperature);
    }

    // Simulate weather changes
    for (i = 0; i < 100; i++) {
        // Randomly increase or decrease temperature in each city
        for (j = 0; j < NUM_CITIES; j++) {
            cities[j].temperature += rand() % 3 - 1;
            if (cities[j].temperature > MAX_TEMP) {
                cities[j].temperature = MAX_TEMP;
            } else if (cities[j].temperature < MIN_TEMP) {
                cities[j].temperature = MIN_TEMP;
            }
        }

        // Print current weather conditions
        printf("\nWeather conditions after %d hours:\n", i + 1);
        for (j = 0; j < NUM_CITIES; j++) {
            printf("City %s: %d degrees Celsius\n", cities[j].name, cities[j].temperature);
        }

        // Save weather data to file
        fp = fopen("weather_data.txt", "a");
        if (fp!= NULL) {
            fprintf(fp, "%d: ", i + 1);
            for (j = 0; j < NUM_CITIES; j++) {
                fprintf(fp, "%s %d ", cities[j].name, cities[j].temperature);
            }
            fprintf(fp, "\n");
            fclose(fp);
        }
    }

    return 0;
}