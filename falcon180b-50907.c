//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_DAYS 365
#define MAX_TEMP 100
#define MIN_TEMP -50
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_WIND_SPEED 100
#define MIN_WIND_SPEED 0
#define MAX_CLOUDINESS 100
#define MIN_CLOUDINESS 0

struct Weather {
    int day;
    int temperature;
    int humidity;
    int windSpeed;
    int cloudiness;
};

struct Weather weather[MAX_DAYS];
int currentDay = 0;

void generateWeather() {
    srand(time(NULL));

    for (int i = 0; i < MAX_DAYS; i++) {
        weather[i].day = i + 1;
        weather[i].temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        weather[i].humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
        weather[i].windSpeed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
        weather[i].cloudiness = rand() % (MAX_CLOUDINESS - MIN_CLOUDINESS + 1) + MIN_CLOUDINESS;
    }
}

void printWeather(int day) {
    printf("Day %d:\n", day);
    printf("Temperature: %d\n", weather[day - 1].temperature);
    printf("Humidity: %d\n", weather[day - 1].humidity);
    printf("Wind Speed: %d\n", weather[day - 1].windSpeed);
    printf("Cloudiness: %d\n", weather[day - 1].cloudiness);
}

int main() {
    generateWeather();

    while (1) {
        printf("Current Day: %d\n", currentDay);
        printf("Press 1 to go to the next day\n");
        printf("Press 2 to print weather information for a specific day\n");
        printf("Press 3 to exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            currentDay++;
            if (currentDay > MAX_DAYS) {
                currentDay = 1;
            }
            break;
        case 2:
            int day;
            printf("Enter day number: ");
            scanf("%d", &day);
            if (day >= 1 && day <= MAX_DAYS) {
                printWeather(day);
            } else {
                printf("Invalid day number\n");
            }
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}