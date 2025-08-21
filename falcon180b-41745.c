//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 365
#define NUM_HOURS 24
#define NUM_MINUTES 60
#define NUM_SECONDS 60

// Function to generate random weather
int generate_weather() {
    int weather = rand() % 4;
    return weather;
}

// Function to print weather
void print_weather(int weather) {
    switch (weather) {
        case 0:
            printf("Sunny\n");
            break;
        case 1:
            printf("Cloudy\n");
            break;
        case 2:
            printf("Rainy\n");
            break;
        case 3:
            printf("Stormy\n");
            break;
        default:
            printf("Invalid weather\n");
            break;
    }
}

// Function to simulate weather for a given number of days
void simulate_weather(int days) {
    int weather;
    for (int i = 0; i < days; i++) {
        weather = generate_weather();
        print_weather(weather);
    }
}

int main() {
    srand(time(NULL));
    int num_days = NUM_DAYS;

    printf("Weather Simulation for %d days:\n", num_days);
    simulate_weather(num_days);

    return 0;
}