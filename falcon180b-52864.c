//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURE 100
#define MIN_TEMPERATURE -50
#define TEMPERATURE_RANGE (MAX_TEMPERATURE - MIN_TEMPERATURE)

int main() {
    int temperature;
    int temperature_change;
    int temperature_trend;
    int previous_temperature;
    int sunny_days;
    int rainy_days;
    int cloudy_days;
    int days;
    int i;

    srand(time(NULL));

    for (i = 0; i < 7; i++) {
        days = rand() % 30 + 1;
        sunny_days = rand() % days;
        rainy_days = rand() % days;
        cloudy_days = days - sunny_days - rainy_days;

        printf("Week %d:\n", i + 1);
        printf("Sunny days: %d\n", sunny_days);
        printf("Rainy days: %d\n", rainy_days);
        printf("Cloudy days: %d\n\n", cloudy_days);

        previous_temperature = rand() % TEMPERATURE_RANGE + MIN_TEMPERATURE;

        for (days = 0; days < 7; days++) {
            temperature_change = rand() % 10 - 5;
            temperature = previous_temperature + temperature_change;

            if (temperature < MIN_TEMPERATURE) {
                temperature = MIN_TEMPERATURE;
            } else if (temperature > MAX_TEMPERATURE) {
                temperature = MAX_TEMPERATURE;
            }

            temperature_trend = rand() % 3;

            switch (temperature_trend) {
                case 0:
                    printf("Day %d: Temperature increased by %d degrees. Current temperature: %d\n", days + 1, temperature_change, temperature);
                    break;
                case 1:
                    printf("Day %d: Temperature decreased by %d degrees. Current temperature: %d\n", days + 1, temperature_change, temperature);
                    break;
                case 2:
                    printf("Day %d: Temperature remained the same. Current temperature: %d\n", days + 1, temperature);
                    break;
            }

            previous_temperature = temperature;
        }

        printf("\n");
    }

    return 0;
}