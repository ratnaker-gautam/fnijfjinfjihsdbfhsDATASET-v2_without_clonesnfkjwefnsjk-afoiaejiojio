//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: visionary
// The Celestial Phone Book
// A Journey Through the Cosmos

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define COUNTOFSTARS 100000
#define MAX_NAME_LENGTH 20
#define MAX_NUMBER_OF_CALLS 5

// Structure to store information about a star
typedef struct {
    char name[MAX_NAME_LENGTH];
    int number_of_calls;
} star_info_t;

// Global array to store information about stars
star_info_t stars[COUNTOFSTARS];

// Function to initialize the star array
void initialize_stars() {
    int i;
    for (i = 0; i < COUNTOFSTARS; i++) {
        stars[i].name[0] = '\0';
        stars[i].number_of_calls = 0;
    }
}

// Function to add a new star to the array
void add_star(char *name) {
    int i;
    for (i = 0; i < COUNTOFSTARS; i++) {
        if (strcmp(stars[i].name, name) == 0) {
            break;
        }
    }
    if (i == COUNTOFSTARS) {
        printf("Error: Star already exists in the phone book.\n");
        return;
    }
    strcpy(stars[i].name, name);
    stars[i].number_of_calls = 0;
}

// Function to make a call to a star
void call_star(char *name) {
    int i;
    for (i = 0; i < COUNTOFSTARS; i++) {
        if (strcmp(stars[i].name, name) == 0) {
            break;
        }
    }
    if (i == COUNTOFSTARS) {
        printf("Error: Star not found in the phone book.\n");
        return;
    }
    stars[i].number_of_calls++;
    printf("You have called star %s %d times.\n", name, stars[i].number_of_calls);
}

// Function to display the information about a star
void display_star(char *name) {
    int i;
    for (i = 0; i < COUNTOFSTARS; i++) {
        if (strcmp(stars[i].name, name) == 0) {
            break;
        }
    }
    if (i == COUNTOFSTARS) {
        printf("Error: Star not found in the phone book.\n");
        return;
    }
    printf("Star %s has been called %d times.\n", name, stars[i].number_of_calls);
}

int main() {
    // Initialize the star array
    initialize_stars();

    // Add some stars to the array
    add_star("Sirius");
    add_star("Canopus");
    add_star("Arcturus");

    // Make some calls to the stars
    call_star("Sirius");
    call_star("Canopus");
    call_star("Arcturus");

    // Display the information about the stars
    display_star("Sirius");
    display_star("Canopus");
    display_star("Arcturus");

    return 0;
}