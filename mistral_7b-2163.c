//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 30
#define NUM_HOURS_PER_DAY 24
#define MIN_TEMPERATURE -20
#define MAX_TEMPERATURE 50

double temperature[NUM_DAYS][NUM_HOURS_PER_DAY];

void generate_random_temperature(int day, int hour) {
    temperature[day][hour] = MIN_TEMPERATURE + (double)rand() / (RAND_MAX / (MAX_TEMPERATURE - MIN_TEMPERATURE + 1));
}

void print_weather(int day, int hour) {
    printf("\nDay %d, Hour %d:", day, hour);
    printf("\nTemperature: %lf degrees Celsius", temperature[day][hour]);
}

int main() {
    srand(time(NULL));

    for (int day = 0; day < NUM_DAYS; day++) {
        for (int hour = 0; hour < NUM_HOURS_PER_DAY; hour++) {
            generate_random_temperature(day, hour);
        }
    }

    int day, hour;
    printf("Weather statistics for the last %d days:\n", NUM_DAYS);
    printf("--------------------------------------------\n");

    for (day = 0; day < NUM_DAYS; day++) {
        double total_temperature = 0;
        int num_hours = 0;

        for (hour = 0; hour < NUM_HOURS_PER_DAY; hour++) {
            total_temperature += temperature[day][hour];
            num_hours++;
        }

        double average_temperature = total_temperature / num_hours;
        printf("\nDay %d average temperature: %lf degrees Celsius", day, average_temperature);
    }

    printf("\nEnter day and hour to check the weather: ");
    scanf("%d%d", &day, &hour);
    print_weather(day, hour);

    return 0;
}