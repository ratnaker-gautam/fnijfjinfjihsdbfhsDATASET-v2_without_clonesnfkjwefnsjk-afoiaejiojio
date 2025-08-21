//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 7
#define NUM_HOURS 24

// Function to generate random weather
void generate_weather(int *weather, int num_days) {
    srand(time(NULL));
    for (int i = 0; i < num_days; i++) {
        weather[i] = rand() % 3; // 0 for sunny, 1 for cloudy, 2 for rainy
    }
}

// Function to print weather forecast
void print_forecast(int *weather, int num_days) {
    for (int i = 0; i < num_days; i++) {
        if (weather[i] == 0) {
            printf("Day %d: Sunny\n", i + 1);
        } else if (weather[i] == 1) {
            printf("Day %d: Cloudy\n", i + 1);
        } else {
            printf("Day %d: Rainy\n", i + 1);
        }
    }
}

// Function to simulate weather changes over time
void simulate_weather(int *weather, int num_hours, int num_days) {
    for (int i = 0; i < num_hours; i++) {
        int new_weather[NUM_DAYS];
        for (int j = 0; j < num_days; j++) {
            if (weather[j] == 0) {
                new_weather[j] = 0;
            } else if (weather[j] == 1) {
                if (rand() % 2 == 0) {
                    new_weather[j] = 0;
                } else {
                    new_weather[j] = 1;
                }
            } else {
                if (rand() % 2 == 0) {
                    new_weather[j] = 1;
                } else {
                    new_weather[j] = 0;
                }
            }
        }
        for (int j = 0; j < num_days; j++) {
            weather[j] = new_weather[j];
        }
    }
}

int main() {
    int weather[NUM_DAYS];
    generate_weather(weather, NUM_DAYS);
    print_forecast(weather, NUM_DAYS);
    simulate_weather(weather, NUM_HOURS, NUM_DAYS);
    print_forecast(weather, NUM_DAYS);
    return 0;
}