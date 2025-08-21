//LLAMA2-13B DATASET v1.0 Category: Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 256
#define MAX_GUESTS 10

// Structure to store information about guests
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char favorite_color[20];
} guest_t;

// Function to generate a random name for a guest
void generate_name(guest_t *g) {
    int i;
    for (i = 0; i < MAX_NAME_LENGTH; i++) {
        g->name[i] = 'A' + (rand() % 26);
    }
}

// Function to generate a random age for a guest
void generate_age(guest_t *g) {
    int age = rand() % 100 + 1;
    g->age = age;
}

// Function to generate a random favorite color for a guest
void generate_favorite_color(guest_t *g) {
    int i;
    for (i = 0; i < 20; i++) {
        g->favorite_color[i] = 'A' + (rand() % 26);
    }
}

// Function to print a list of guests
void print_guests(guest_t *guests, int num_guests) {
    int i;
    for (i = 0; i < num_guests; i++) {
        printf("Guest %d: %s (%d years old, favorite color: %s)\n", i, guests[i].name, guests[i].age, guests[i].favorite_color);
    }
}

int main() {
    // Create an array of guests
    guest_t guests[MAX_GUESTS];

    // Generate random names, ages, and favorite colors for each guest
    int i;
    for (i = 0; i < MAX_GUESTS; i++) {
        generate_name(&guests[i]);
        generate_age(&guests[i]);
        generate_favorite_color(&guests[i]);
    }

    // Print the list of guests
    print_guests(guests, MAX_GUESTS);

    return 0;
}