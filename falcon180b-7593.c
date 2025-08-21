//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_CITIES 100
#define MAX_DAYS 365
#define MIN_TEMP -100
#define MAX_TEMP 100

struct City {
    char name[20];
    int x;
    int y;
    int temperature;
    int humidity;
};

struct Day {
    int day;
    struct City cities[MAX_CITIES];
};

void generate_cities(struct City cities[], int num_cities) {
    srand(time(NULL));
    for (int i = 0; i < num_cities; i++) {
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
        sprintf(cities[i].name, "City %d", i+1);
        cities[i].temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        cities[i].humidity = rand() % 101;
    }
}

void simulate_day(struct Day day, int day_num) {
    for (int i = 0; i < day.day; i++) {
        for (int j = 0; j < day.cities[0].temperature; j++) {
            printf(".");
        }
        printf("\n");
    }
}

int main() {
    struct City cities[MAX_CITIES];
    generate_cities(cities, 10);

    struct Day days[MAX_DAYS];
    for (int i = 0; i < MAX_DAYS; i++) {
        days[i].day = rand() % 365 + 1;
        for (int j = 0; j < 10; j++) {
            days[i].cities[j] = cities[j];
        }
    }

    int user_choice;
    do {
        printf("Weather Simulation\n");
        printf("1. Simulate a day\n");
        printf("2. Simulate a year\n");
        printf("3. Exit\n");
        scanf("%d", &user_choice);

        switch (user_choice) {
            case 1:
                int day_num;
                printf("Enter day number: ");
                scanf("%d", &day_num);
                if (day_num >= 1 && day_num <= MAX_DAYS) {
                    simulate_day(days[day_num-1], days[day_num-1].day);
                } else {
                    printf("Invalid day number.\n");
                }
                break;
            case 2:
                for (int i = 0; i < MAX_DAYS; i++) {
                    simulate_day(days[i], days[i].day);
                }
                break;
            case 3:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (user_choice!= 3);

    return 0;
}