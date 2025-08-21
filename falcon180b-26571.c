//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10
#define MAX_DAYS 30

typedef struct {
    char name[20];
    int temperature;
    int humidity;
} City;

void generateRandomCity(City *city) {
    strcpy(city->name, "City ");
    city->temperature = rand() % 40 - 20;
    city->humidity = rand() % 100;
}

void printCity(City city) {
    printf("Name: %s\n", city.name);
    printf("Temperature: %d°C\n", city.temperature);
    printf("Humidity: %d%%\n", city.humidity);
}

int main() {
    srand(time(NULL));

    City cities[MAX_CITIES];
    for (int i = 0; i < MAX_CITIES; i++) {
        generateRandomCity(&cities[i]);
    }

    int numDays;
    printf("Enter the number of days to simulate (max %d): ", MAX_DAYS);
    scanf("%d", &numDays);

    for (int day = 1; day <= numDays; day++) {
        printf("\nDay %d:\n", day);
        for (int i = 0; i < MAX_CITIES; i++) {
            City *city = &cities[i];
            city->temperature += rand() % 5 - 2;
            if (city->temperature < -20) {
                city->temperature = -20;
            } else if (city->temperature > 40) {
                city->temperature = 40;
            }
            city->humidity += rand() % 5;
            if (city->humidity < 0) {
                city->humidity = 0;
            } else if (city->humidity > 100) {
                city->humidity = 100;
            }
            printCity(*city);
        }
    }

    return 0;
}