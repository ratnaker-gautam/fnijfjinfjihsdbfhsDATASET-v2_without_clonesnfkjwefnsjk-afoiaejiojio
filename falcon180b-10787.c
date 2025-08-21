//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_DAYS 365

struct Weather {
    int temperature;
    int humidity;
};

struct City {
    char name[50];
    struct Weather weather[MAX_DAYS];
};

void generateRandomWeather(struct Weather *weather)
{
    weather->temperature = rand() % 101;
    weather->humidity = rand() % 101;
}

void generateRandomCity(struct City *city)
{
    for (int i = 0; i < MAX_DAYS; i++) {
        generateRandomWeather(&city->weather[i]);
    }
}

int main()
{
    srand(time(0));

    struct City cities[MAX_CITIES];

    for (int i = 0; i < MAX_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        generateRandomCity(&cities[i]);
    }

    int choice;
    while (1) {
        printf("1. Display weather for a city\n2. Display weather for all cities\n3. Exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            int cityIndex;
            printf("Enter city index (1-%d): ", MAX_CITIES);
            scanf("%d", &cityIndex);

            if (cityIndex >= 1 && cityIndex <= MAX_CITIES) {
                printf("Weather for City %s:\n", cities[cityIndex - 1].name);

                for (int i = 0; i < MAX_DAYS; i++) {
                    printf("Day %d: Temperature = %d, Humidity = %d\n", i + 1, cities[cityIndex - 1].weather[i].temperature, cities[cityIndex - 1].weather[i].humidity);
                }
            } else {
                printf("Invalid city index.\n");
            }
        } else if (choice == 2) {
            for (int i = 0; i < MAX_CITIES; i++) {
                printf("Weather for City %s:\n", cities[i].name);

                for (int j = 0; j < MAX_DAYS; j++) {
                    printf("Day %d: Temperature = %d, Humidity = %d\n", j + 1, cities[i].weather[j].temperature, cities[i].weather[j].humidity);
                }
            }
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}