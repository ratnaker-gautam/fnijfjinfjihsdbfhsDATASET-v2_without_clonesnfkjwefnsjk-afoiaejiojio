//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TIME_POINTS 5
#define LOCATION_LENGTH 50

typedef struct {
    char event[100];
    char location[LOCATION_LENGTH];
    int year;
} TimePoint;

TimePoint history[MAX_TIME_POINTS];

void initialize_time_points() {
    strcpy(history[0].event, "Invention of the Wheel");
    strcpy(history[0].location, "Mesopotamia");
    history[0].year = 3500;

    strcpy(history[1].event, "Construction of the Great Pyramid");
    strcpy(history[1].location, "Giza, Egypt");
    history[1].year = 2580;

    strcpy(history[2].event, "Signing of the Declaration of Independence");
    strcpy(history[2].location, "Philadelphia, USA");
    history[2].year = 1776;

    strcpy(history[3].event, "First Moon Landing");
    strcpy(history[3].location, "Moon");
    history[3].year = 1969;

    strcpy(history[4].event, "First Successful Human Cloning");
    strcpy(history[4].location, "Cloning Labs, USA");
    history[4].year = 2002;
}

void display_time_points() {
    printf("\nTime Points of Interest:\n");
    for(int i = 0; i < MAX_TIME_POINTS; i++) {
        printf("[%d] %s, %s - %d\n", i + 1, history[i].event, history[i].location, history[i].year);
    }
}

void travel_to_time(int choice) {
    if (choice < 1 || choice > MAX_TIME_POINTS) {
        printf("Invalid time travel choice. Please select a valid option.\n");
        return;
    }

    TimePoint destination = history[choice - 1];
    printf("\nTraveling to %d...\n", destination.year);
    printf("Event: %s\nLocation: %s\n", destination.event, destination.location);
    // Simulate time travel with some fun delay
    for (int i = 3; i > 0; i--) {
        printf("Time warp in... %d\n", i);
        sleep(1);
    }
    printf("Welcome to the year %d! Enjoy your stay!\n", destination.year);
    printf("But remember: No messing with the past!\n");
}

int read_user_choice() {
    int choice;
    printf("Enter the number of the time point you want to travel to (1-%d): ", MAX_TIME_POINTS);
    scanf("%d", &choice);
    return choice;
}

int main() {
    int user_choice;
    char continue_traveling;

    printf("Welcome to the Time Travel Simulator!\n");
    printf("Where the past, present, and future converge...\n");
    sleep(2); // Simulate suspense

    initialize_time_points();

    do {
        display_time_points();
        user_choice = read_user_choice();
        travel_to_time(user_choice);
        
        printf("\nWould you like to travel again? (y/n): ");
        getchar(); // Consume extra newline
        scanf("%c", &continue_traveling);
    } while (continue_traveling == 'y' || continue_traveling == 'Y');

    printf("Thank you for using the Time Travel Simulator! Time waits for no one!\n");
    return 0;
}