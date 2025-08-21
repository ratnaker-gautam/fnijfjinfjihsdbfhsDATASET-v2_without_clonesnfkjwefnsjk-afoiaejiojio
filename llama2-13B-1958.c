//LLAMA2-13B DATASET v1.0 Category: Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 256
#define MAX_GUESTS 10

// Structure to store information about a guest
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char email[MAX_NAME_LENGTH];
} guest_t;

// Function to generate a random name for a guest
void generate_name(guest_t *g) {
    int i, j;
    for (i = 0; i < MAX_NAME_LENGTH; i++) {
        g->name[i] = 'A' + (rand() % 26);
    }
    g->name[i] = '\0';
}

// Function to generate a random age for a guest
void generate_age(guest_t *g) {
    int age = rand() % 100 + 1;
    g->age = age;
}

// Function to generate a random email address for a guest
void generate_email(guest_t *g) {
    int i, j;
    for (i = 0; i < MAX_NAME_LENGTH; i++) {
        g->email[i] = 'a' + (rand() % 26);
    }
    g->email[i] = '\0';
}

// Function to create a new guest
void create_guest(guest_t *g) {
    generate_name(g);
    generate_age(g);
    generate_email(g);
}

// Function to print a list of all guests
void print_guests(guest_t *guests, int num_guests) {
    int i;
    for (i = 0; i < num_guests; i++) {
        printf("%d. %s (%d years old, %s)\n", i + 1, guests[i].name, guests[i].age, guests[i].email);
    }
}

int main() {
    // Create an array of guests
    guest_t guests[MAX_GUESTS];
    int num_guests = 0;

    // Create some guests
    for (int i = 0; i < MAX_GUESTS; i++) {
        create_guest(&guests[i]);
        num_guests++;
    }

    // Print the list of all guests
    print_guests(guests, num_guests);

    return 0;
}