//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MIN_TEMP -50
#define MAX_TEMP 50

int main() {
    int day = 0;
    int temperature[MAX_DAYS];
    int temp_sum = 0;
    int temp_count = 0;
    int avg_temp = 0;
    int max_temp = MIN_TEMP;
    int min_temp = MAX_TEMP;

    srand(time(NULL));

    // Initialize weather data
    for (int i = 0; i < MAX_DAYS; i++) {
        temperature[i] = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    }

    // Simulate weather changes over time
    while (day < MAX_DAYS) {
        printf("\nDay %d:\n", day + 1);
        for (int i = 0; i < 24; i++) {
            int hour_temp = temperature[day] + rand() % 10 - 5;
            if (hour_temp < MIN_TEMP) {
                hour_temp = MIN_TEMP;
            } else if (hour_temp > MAX_TEMP) {
                hour_temp = MAX_TEMP;
            }
            printf("%02d:00 - %d°C\n", i, hour_temp);
        }
        day++;
    }

    // Calculate average temperature and extreme temperatures
    for (int i = 0; i < MAX_DAYS; i++) {
        temp_sum += temperature[i];
        temp_count++;
        if (temperature[i] > max_temp) {
            max_temp = temperature[i];
        }
        if (temperature[i] < min_temp) {
            min_temp = temperature[i];
        }
    }
    avg_temp = temp_sum / temp_count;

    printf("\nAverage temperature: %d°C\n", avg_temp);
    printf("Highest temperature: %d°C\n", max_temp);
    printf("Lowest temperature: %d°C\n", min_temp);

    return 0;
}