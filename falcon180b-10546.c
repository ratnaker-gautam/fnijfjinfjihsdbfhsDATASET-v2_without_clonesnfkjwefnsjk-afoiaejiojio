//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_DAYS 30

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
} Weather;

void generateRandomWeather(Weather* weather) {
    weather->temperature = rand() % 30 + 1;
    weather->humidity = rand() % 100;
    weather->windSpeed = rand() % 11 + 1;
}

void printWeather(const Weather* weather) {
    printf("Temperature: %d°C\n", weather->temperature);
    printf("Humidity: %d%%\n", weather->humidity);
    printf("Wind Speed: %d m/s\n", weather->windSpeed);
}

int main() {
    srand(time(NULL));

    Weather weather[MAX_DAYS];
    int userChoice;

    for (int i = 0; i < MAX_DAYS; ++i) {
        generateRandomWeather(&weather[i]);
        printWeather(&weather[i]);
    }

    do {
        printf("\nEnter your choice:\n");
        printf("1. Forecast for next 7 days\n");
        printf("2. Detailed forecast for a specific day\n");
        printf("3. Exit\n");
        scanf("%d", &userChoice);

        switch (userChoice) {
        case 1:
            for (int i = 0; i < 7; ++i) {
                generateRandomWeather(&weather[i]);
                printWeather(&weather[i]);
            }
            break;

        case 2:
            printf("Enter the day number (1-%d): ", MAX_DAYS - 1);
            scanf("%d", &userChoice);
            --userChoice;

            if (userChoice >= 0 && userChoice < MAX_DAYS) {
                printWeather(&weather[userChoice]);
            } else {
                printf("Invalid day number.\n");
            }
            break;

        case 3:
            printf("Thank you for using our weather simulation.\n");
            break;

        default:
            printf("Invalid choice.\n");
        }
    } while (userChoice!= 3);

    return 0;
}