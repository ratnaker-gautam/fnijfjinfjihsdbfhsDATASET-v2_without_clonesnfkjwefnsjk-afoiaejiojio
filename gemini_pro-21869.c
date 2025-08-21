//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of years to travel
#define MAX_YEARS 100

// Define the possible events that can occur during time travel
typedef enum {
    EVENT_NONE,
    EVENT_MEET_DINOSAUR,
    EVENT_MEET_ALIENS,
    EVENT_WIN_LOTTERY,
    EVENT_LOSE_EVERYTHING
} event_type;

// Define the structure to store the time travel experience
typedef struct {
    int year;
    event_type event;
} time_travel_experience;

// Function to generate a random time travel experience
time_travel_experience generate_random_time_travel_experience() {
    // Get the current time
    time_t current_time = time(NULL);

    // Generate a random year to travel to
    int year = rand() % MAX_YEARS + 1;

    // Generate a random event that occurred during time travel
    event_type event = rand() % 5;

    // Return the time travel experience
    return (time_travel_experience) { year, event };
}

// Function to print the time travel experience
void print_time_travel_experience(time_travel_experience experience) {
    // Print the year that was traveled to
    printf("You traveled to the year %d.\n", experience.year);

    // Print the event that occurred during time travel
    switch (experience.event) {
        case EVENT_NONE:
            printf("Nothing happened during your time travel experience.\n");
            break;
        case EVENT_MEET_DINOSAUR:
            printf("You met a dinosaur during your time travel experience!\n");
            break;
        case EVENT_MEET_ALIENS:
            printf("You met aliens during your time travel experience!\n");
            break;
        case EVENT_WIN_LOTTERY:
            printf("You won the lottery during your time travel experience!\n");
            break;
        case EVENT_LOSE_EVERYTHING:
            printf("You lost everything during your time travel experience.\n");
            break;
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random time travel experience
    time_travel_experience experience = generate_random_time_travel_experience();

    // Print the time travel experience
    print_time_travel_experience(experience);

    return 0;
}