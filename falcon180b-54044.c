//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 365

typedef struct {
    int temp;
    int humidity;
    int windSpeed;
    int cloudCoverage;
} Weather;

int main() {
    srand(time(NULL));

    Weather weather[NUM_DAYS];

    for (int i = 0; i < NUM_DAYS; i++) {
        weather[i].temp = rand() % 100;
        weather[i].humidity = rand() % 100;
        weather[i].windSpeed = rand() % 100;
        weather[i].cloudCoverage = rand() % 100;
    }

    int userChoice;

    do {
        printf("Welcome to the weather simulation!\n");
        printf("Please choose an option:\n");
        printf("1. View daily weather\n");
        printf("2. View monthly weather\n");
        printf("3. View yearly weather\n");
        printf("4. Exit\n");
        scanf("%d", &userChoice);

        switch (userChoice) {
            case 1:
                for (int i = 0; i < NUM_DAYS; i++) {
                    printf("Day %d:\n", i + 1);
                    printf("Temperature: %d\n", weather[i].temp);
                    printf("Humidity: %d\n", weather[i].humidity);
                    printf("Wind Speed: %d\n", weather[i].windSpeed);
                    printf("Cloud Coverage: %d\n\n", weather[i].cloudCoverage);
                }
                break;
            case 2:
                printf("Monthly weather not supported yet.\n");
                break;
            case 3:
                printf("Yearly weather not supported yet.\n");
                break;
            case 4:
                printf("Thank you for using the weather simulation.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (userChoice!= 4);

    return 0;
}