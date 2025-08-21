//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int day = 1;
    int month = 1;
    int year = 2021;
    int temperature = 20;
    int humidity = 50;
    int windSpeed = 10;
    int precipitation = 0;
    int cloudCover = 20;

    srand(time(NULL));

    while (day <= 31) {
        printf("Day %d of %d/%d/%d\n", day, month, year, temperature);
        printf("Temperature: %dC\n", temperature);
        printf("Humidity: %d%%\n", humidity);
        printf("Wind Speed: %d km/h\n", windSpeed);
        printf("Precipitation: %d mm\n", precipitation);
        printf("Cloud Cover: %d%%\n", cloudCover);
        printf("\n");

        if (temperature > 25 && humidity > 70) {
            printf("Warning: High Temperature and Humidity Levels\n");
        }

        if (windSpeed > 50) {
            printf("Warning: High Wind Speed\n");
        }

        if (precipitation > 0) {
            printf("Warning: Precipitation Today\n");
        }

        if (cloudCover > 90) {
            printf("Warning: Heavy Cloud Cover\n");
        }

        if (day == 31) {
            printf("End of month.\n");
            break;
        } else {
            temperature += rand() % 5 - 2;
            humidity += rand() % 10;
            windSpeed += rand() % 10;
            precipitation += rand() % 5;
            cloudCover += rand() % 10;
            day++;
        }
    }

    return 0;
}