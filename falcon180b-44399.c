//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5
#define MAX_TEMP 100

// function to generate random temperature
int rand_temp() {
    return rand() % MAX_TEMP;
}

// function to print weather for a city
void print_weather(char *city, int temp) {
    printf("%s: %d degrees\n", city, temp);
}

// function to simulate weather for all cities
void simulate_weather() {
    int temp[NUM_CITIES];
    char *cities[NUM_CITIES] = {"New York", "Los Angeles", "Chicago", "Houston", "Philadelphia"};

    // initialize temperatures
    for (int i = 0; i < NUM_CITIES; i++) {
        temp[i] = rand_temp();
    }

    // simulate weather for 24 hours
    for (int i = 0; i < 24; i++) {
        // print current temperatures
        printf("Current weather:\n");
        for (int j = 0; j < NUM_CITIES; j++) {
            print_weather(cities[j], temp[j]);
        }

        // update temperatures
        for (int j = 0; j < NUM_CITIES; j++) {
            temp[j] += rand_temp() - temp[j];
        }

        // wait for 1 hour
        sleep(3600);
    }
}

int main() {
    srand(time(NULL));
    simulate_weather();
    return 0;
}