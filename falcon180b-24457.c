//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 30
#define MIN_TEMP -10
#define MAX_TEMP 40

// Function to generate random weather for a given day
int generate_weather(int day) {
    int weather = rand() % 3; // 0 = sunny, 1 = cloudy, 2 = rainy
    if (day < 10 || day > 20) {
        weather = (weather + 1) % 3; // Increase chance of rain during mid-month
    }
    return weather;
}

// Function to print weather for a given day
void print_weather(int day, int weather) {
    switch (weather) {
        case 0:
            printf("Day %d: It's a beautiful, sunny day.\n", day);
            break;
        case 1:
            printf("Day %d: The sky is cloudy.\n", day);
            break;
        case 2:
            printf("Day %d: It's raining cats and dogs!\n", day);
            break;
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator with current time

    // Initialize arrays to store temperature and weather for each day
    int temp[MAX_DAYS];
    int weather[MAX_DAYS];

    // Loop through each day and generate weather
    for (int i = 1; i <= MAX_DAYS; i++) {
        temp[i - 1] = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        weather[i - 1] = generate_weather(i);
    }

    // Print weather forecast for each day
    for (int i = 1; i <= MAX_DAYS; i++) {
        printf("Day %d forecast: Temperature - %d degrees Celsius, Weather - ", i, temp[i - 1]);
        print_weather(i, weather[i - 1]);
    }

    return 0;
}