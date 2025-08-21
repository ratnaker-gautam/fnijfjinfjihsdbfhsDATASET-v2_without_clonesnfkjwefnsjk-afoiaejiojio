//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 100

// Function to print the weather condition
void print_weather(int weather) {
    switch(weather) {
        case 1:
            printf("It is a sunny day.\n");
            break;
        case 2:
            printf("It is a cloudy day.\n");
            break;
        case 3:
            printf("It is a rainy day.\n");
            break;
        case 4:
            printf("It is a stormy day.\n");
            break;
        default:
            printf("Invalid weather condition.\n");
            break;
    }
}

// Function to generate a random weather condition
int generate_weather() {
    int weather = rand() % 5;
    if (weather < 0) {
        weather += 5;
    }
    return weather;
}

// Function to simulate a day
void simulate_day(int day) {
    int weather = generate_weather();
    printf("Day %d: ", day);
    print_weather(weather);
}

int main() {
    srand(time(NULL));

    // Simulate weather for 100 days
    for (int i = 1; i <= MAX_DAYS; i++) {
        simulate_day(i);
    }

    return 0;
}