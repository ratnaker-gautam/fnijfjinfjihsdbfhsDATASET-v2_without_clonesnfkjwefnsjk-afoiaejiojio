//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 30
#define MIN_TEMP -20
#define MAX_TEMP 40
#define TEMP_RANGE (MAX_TEMP - MIN_TEMP)

// Function to generate a random temperature within the given range
int generate_temp(int min_temp, int max_temp) {
    return rand() % (max_temp - min_temp + 1) + min_temp;
}

// Function to print the weather for a given day
void print_weather(int day, int temp) {
    if (temp < 0) {
        printf("Day %d: It's freezing cold at %d degrees below zero.\n", day, -temp);
    } else if (temp < 20) {
        printf("Day %d: It's chilly at %d degrees.\n", day, temp);
    } else if (temp < 30) {
        printf("Day %d: It's warm at %d degrees.\n", day, temp);
    } else {
        printf("Day %d: It's scorching hot at %d degrees.\n", day, temp);
    }
}

// Recursive function to simulate weather for a given number of days
void simulate_weather(int days_left, int current_temp) {
    if (days_left <= 0) {
        return;
    }

    int temp_change = generate_temp(-5, 5); // Random temperature change between -5 and 5 degrees
    current_temp += temp_change;

    if (current_temp < MIN_TEMP) {
        current_temp = MIN_TEMP;
    } else if (current_temp > MAX_TEMP) {
        current_temp = MAX_TEMP;
    }

    print_weather(days_left, current_temp);

    simulate_weather(days_left - 1, current_temp);
}

int main() {
    srand(time(NULL));

    int num_days = rand() % MAX_DAYS + 1; // Random number of days between 1 and 30

    printf("Weather forecast for the next %d days:\n", num_days);

    simulate_weather(num_days, generate_temp(MIN_TEMP, MAX_TEMP));

    return 0;
}