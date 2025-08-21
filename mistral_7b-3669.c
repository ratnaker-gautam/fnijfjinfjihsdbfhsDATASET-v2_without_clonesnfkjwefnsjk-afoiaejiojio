//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5

typedef struct {
    char name[20];
    float temperature;
    float humidity;
    float precipitation;
} CityWeather;

int main() {
    srand(time(NULL));

    CityWeather cities[NUM_CITIES];

    // Initialize city names
    strcpy(cities[0].name, "New York");
    strcpy(cities[1].name, "Los Angeles");
    strcpy(cities[2].name, "Chicago");
    strcpy(cities[3].name, "Miami");
    strcpy(cities[4].name, "Houston");

    // Initialize initial weather conditions
    cities[0].temperature = 68.5;
    cities[1].temperature = 75.2;
    cities[2].temperature = 60.1;
    cities[3].temperature = 81.3;
    cities[4].temperature = 78.9;

    // Simulate weather for 10 days
    for (int day = 1; day <= 10; day++) {
        printf("\nDay %d:\n", day);

        // Generate random temperature changes for each city
        for (int i = 0; i < NUM_CITIES; i++) {
            float temp_change = ((float) rand() / RAND_MAX) * 5.0 - 2.5;
            cities[i].temperature += temp_change;

            // Generate random humidity changes for each city
            float humidity_change = ((float) rand() / RAND_MAX) * 10.0;
            cities[i].humidity += humidity_change;

            // Generate random precipitation for each city
            if ((rand() % 10) == 0) {
                cities[i].precipitation = 0.1;
                printf("%s: It rained %d mm.\n", cities[i].name, (int) (cities[i].precipitation * 10));
            } else {
                cities[i].precipitation = 0.0;
            }

            // Print current weather conditions for each city
            printf("%s: Temperature = %.2f degrees Celsius, Humidity = %.2f%%, Precipitation = %.2f mm\n",
                   cities[i].name, cities[i].temperature, cities[i].humidity * 100, cities[i].precipitation * 10);
        }
    }

    return 0;
}