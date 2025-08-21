//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MAX_HOURS 24
#define MIN_TEMP -20
#define MAX_TEMP 50

typedef struct {
    int day;
    int hour;
    int temperature;
} Weather;

void generate_weather(Weather* weather, int start_day, int start_hour, int end_day, int end_hour) {
    srand(time(NULL));
    for (int i = start_day; i <= end_day; i++) {
        for (int j = start_hour; j <= end_hour; j++) {
            weather[i * MAX_HOURS + j].day = i;
            weather[i * MAX_HOURS + j].hour = j;
            weather[i * MAX_HOURS + j].temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        }
    }
}

void print_weather(Weather* weather, int day, int hour) {
    for (int i = 0; i < MAX_DAYS * MAX_HOURS; i++) {
        if (weather[i].day == day && weather[i].hour == hour) {
            printf("%d:%02d - %d°C\n", weather[i].hour, weather[i].day, weather[i].temperature);
            return;
        }
    }
    printf("Weather data not found.\n");
}

int main() {
    Weather weather[MAX_DAYS * MAX_HOURS];
    generate_weather(weather, 1, 0, 7, 23);

    int choice;
    do {
        printf("\nWeather Forecast\n");
        printf("1. Check weather by day and hour\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter day (1-7): ");
            int day;
            scanf("%d", &day);
            printf("Enter hour (0-23): ");
            int hour;
            scanf("%d", &hour);
            print_weather(weather, day, hour);
            break;
        case 2:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice. Try again.\n");
        }
    } while (choice!= 2);

    return 0;
}