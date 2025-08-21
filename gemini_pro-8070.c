//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIME_TRAVELERS 10
#define MAX_TIME_TRAVEL_YEARS 1000

struct time_traveler {
    int id;
    int year_of_birth;
    int year_of_destination;
};

struct time_machine {
    int id;
    int year_of_departure;
    int year_of_arrival;
    struct time_traveler *passengers[MAX_TIME_TRAVELERS];
    int num_passengers;
};

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of time travelers
    struct time_traveler time_travelers[MAX_TIME_TRAVELERS];
    for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
        // Generate a random year of birth
        time_travelers[i].year_of_birth = rand() % 2023;

        // Generate a random year of destination
        time_travelers[i].year_of_destination = rand() % 2023;
    }

    // Create an array of time machines
    struct time_machine time_machines[MAX_TIME_TRAVELERS];
    for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
        // Generate a random year of departure
        time_machines[i].year_of_departure = rand() % 2023;

        // Generate a random year of arrival
        time_machines[i].year_of_arrival = rand() % 2023;

        // Generate a random number of passengers
        time_machines[i].num_passengers = rand() % MAX_TIME_TRAVELERS;

        // Assign passengers to the time machine
        for (int j = 0; j < time_machines[i].num_passengers; j++) {
            time_machines[i].passengers[j] = &time_travelers[rand() % MAX_TIME_TRAVELERS];
        }
    }

    // Print the time travelers
    for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
        printf("Time traveler %d:\n", time_travelers[i].id);
        printf("    Year of birth: %d\n", time_travelers[i].year_of_birth);
        printf("    Year of destination: %d\n", time_travelers[i].year_of_destination);
        printf("\n");
    }

    // Print the time machines
    for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
        printf("Time machine %d:\n", time_machines[i].id);
        printf("    Year of departure: %d\n", time_machines[i].year_of_departure);
        printf("    Year of arrival: %d\n", time_machines[i].year_of_arrival);
        printf("    Num passengers: %d\n", time_machines[i].num_passengers);
        printf("    Passengers:\n");
        for (int j = 0; j < time_machines[i].num_passengers; j++) {
            printf("        %d\n", time_machines[i].passengers[j]->id);
        }
        printf("\n");
    }

    return 0;
}