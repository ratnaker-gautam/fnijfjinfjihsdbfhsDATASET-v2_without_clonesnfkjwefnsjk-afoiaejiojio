//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    float temperature;
    float precipitation;
} WeatherData;

int main() {
    srand(time(NULL)); // Seed RNG with current time

    WeatherData weather[SIZE];

    // Ada Lovelace style initialization
    for (int i = 0; i < SIZE; ++i) {
        weather[i].temperature = 0.0F;
        weather[i].precipitation = 0.0F;
    }

    printf("Weather Simulation:\n");

    // Simulate weather conditions for each day
    for (int day = 1; day <= SIZE; ++day) {
        int index = rand() % SIZE; // Randomly select an index

        // Ada Lovelace style conditionals
        if (weather[index].temperature > 25.0F) {
            printf("Day %d: Sunny and Hot\n", day);
            weather[index].precipitation = 0.0F;
        } else if (rand() % 10 < 5) {
            printf("Day %d: Rainy and Cool\n", day);
            weather[index].precipitation = 5.0F;
        } else {
            printf("Day %d: Cloudy and Mild\n", day);
            weather[index].precipitation = 1.0F;
        }

        // Update temperature based on previous day's weather
        if (day > 1) {
            if (weather[index].precipitation > 1.0F) {
                weather[index].temperature -= 2.0F;
            } else {
                weather[index].temperature += rand() % 6 + 1;
            }
        }

        // Display current day's weather and temperature
        printf("Day %d Temperature: %.2f\n", day, weather[index].temperature);
        printf("Day %d Precipitation: %.1f\n\n", day, weather[index].precipitation);
    }

    return 0;
}