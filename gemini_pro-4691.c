//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 25
#define MAX_EPOCH_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    int year;
    int month;
    int day;
} TimeTraveler;

void printTimeTraveler(TimeTraveler traveler) {
    printf("Name: %s\n", traveler.name);
    printf("Year: %d\n", traveler.year);
    printf("Month: %d\n", traveler.month);
    printf("Day: %d\n", traveler.day);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of time travelers
    TimeTraveler travelers[10];

    // Initialize the travelers with random names and epochs
    for (int i = 0; i < 10; i++) {
        // Generate a random name
        char name[MAX_NAME_LEN];
        for (int j = 0; j < MAX_NAME_LEN; j++) {
            name[j] = (rand() % 26) + 'a';
        }
        name[MAX_NAME_LEN - 1] = '\0';
        strcpy(travelers[i].name, name);

        // Generate a random epoch
        int year = (rand() % 2000) + 1;
        int month = (rand() % 12) + 1;
        int day = (rand() % 31) + 1;
        travelers[i].year = year;
        travelers[i].month = month;
        travelers[i].day = day;
    }

    // Print the travelers
    printf("Time Travelers:\n");
    for (int i = 0; i < 10; i++) {
        printTimeTraveler(travelers[i]);
        printf("\n");
    }

    return 0;
}