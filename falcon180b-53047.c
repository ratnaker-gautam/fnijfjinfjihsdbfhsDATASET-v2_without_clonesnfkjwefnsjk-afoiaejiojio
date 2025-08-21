//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Function to print the weather conditions
void print_weather(char* location, int temperature, char* conditions) {
    printf("The weather in %s is currently %d degrees Celsius with %s conditions.\n", location, temperature, conditions);
}

// Function to generate random weather conditions
char* generate_conditions(int temperature) {
    if (temperature >= 0 && temperature <= 10) {
        return "freezing";
    } else if (temperature >= 11 && temperature <= 20) {
        return "cold";
    } else if (temperature >= 21 && temperature <= 30) {
        return "mild";
    } else if (temperature >= 31 && temperature <= 40) {
        return "warm";
    } else {
        return "hot";
    }
}

// Function to simulate one day of weather
void simulate_day(char* location, int initial_temperature) {
    int temperature = initial_temperature;
    char* conditions = generate_conditions(temperature);

    printf("Day 1 in %s:\n", location);
    print_weather(location, temperature, conditions);

    for (int i = 1; i <= 23; i++) {
        temperature += (rand() % 6) - 3;
        if (temperature < 0) {
            temperature = 0;
        } else if (temperature > 40) {
            temperature = 40;
        }
        conditions = generate_conditions(temperature);
        printf("Hour %d in %s: %s\n", i, location, conditions);
    }
}

int main() {
    srand(time(NULL));

    char* location = "London";
    int initial_temperature = rand() % 31 + 10;

    printf("Welcome to the weather simulation for %s.\n", location);
    simulate_day(location, initial_temperature);

    return 0;
}