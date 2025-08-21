//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define MAX_GUESTS 10

typedef struct Guest {
    char name[20];
    int room_number;
    int num_days;
    float total_cost;
} Guest;

Guest guests[MAX_GUESTS];

void calculate_total_cost(Guest *guest) {
    int days = guest->num_days;
    float rate = 1000; // Assume a rate of $1000 per night
    guest->total_cost = days * rate;
}

void print_guest_info(Guest guest) {
    printf("Name: %s\n", guest.name);
    printf("Room Number: %d\n", guest.room_number);
    printf("Number of Days: %d\n", guest.num_days);
    printf("Total Cost: $%.2f\n", guest.total_cost);
}

int main() {
    int i = 0;

    // Create and initialize guests
    for (i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = '\0';
        guests[i].room_number = 0;
        guests[i].num_days = 0;
        guests[i].total_cost = 0.0f;
    }

    // Calculate total cost for each guest
    for (i = 0; i < MAX_GUESTS; i++) {
        calculate_total_cost(&guests[i]);
    }

    // Print guest information
    for (i = 0; i < MAX_GUESTS; i++) {
        print_guest_info(guests[i]);
    }

    return 0;
}