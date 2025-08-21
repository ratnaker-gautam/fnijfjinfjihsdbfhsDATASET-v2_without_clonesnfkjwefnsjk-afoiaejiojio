//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: configurable
/* This program calculates the probability of an alien invasion based on user input. */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_EVENTS 5
#define TOTAL_POINTS 100

struct event {
    char name[50];
    int points;
};

void print_events(struct event events[], int num_events) {
    printf("Events:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%d. %s (%d points)\n", i+1, events[i].name, events[i].points);
    }
}

int main() {
    srand(time(NULL));
    struct event events[NUM_EVENTS] = {{"UFO sighting", 5}, {"Crop circle formation", 10}, {"Animal mutilation", 15}, {"Government cover-up", 20}, {"Alien abduction", 30}};
    int num_events = NUM_EVENTS;
    int total_points = TOTAL_POINTS;

    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("We will ask you a series of questions to determine the likelihood of an alien invasion.\n");
    printf("Please answer honestly for accurate results.\n\n");

    int points = 0;
    int event_index;

    // Ask questions and award points based on answers
    printf("Have you ever seen a UFO? (y/n)\n");
    if (scanf("%s", "y") == 1) {
        points += events[0].points;
    }
    printf("Have you ever witnessed a crop circle formation? (y/n)\n");
    if (scanf("%s", "y") == 1) {
        points += events[1].points;
    }
    printf("Have you ever encountered an animal mutilation? (y/n)\n");
    if (scanf("%s", "y") == 1) {
        points += events[2].points;
    }
    printf("Do you believe the government is covering up alien activity? (y/n)\n");
    if (scanf("%s", "y") == 1) {
        points += events[3].points;
    }
    printf("Have you ever been abducted by aliens? (y/n)\n");
    if (scanf("%s", "y") == 1) {
        points += events[4].points;
    }

    // Determine probability based on total points
    if (points <= total_points/4) {
        printf("The probability of an alien invasion is low.\n");
    } else if (points <= total_points/2) {
        printf("The probability of an alien invasion is moderate.\n");
    } else if (points <= total_points*3/4) {
        printf("The probability of an alien invasion is high.\n");
    } else {
        printf("The probability of an alien invasion is very high.\n");
    }

    return 0;
}