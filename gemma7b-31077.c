//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 10

typedef struct Guest {
    char name[50];
    int room_number;
    int num_of_days;
    float total_cost;
} Guest;

Guest guests[MAX_GUESTS];

void add_guest(Guest guest) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].room_number == 0) {
            guests[i] = guest;
            return;
        }
    }

    printf("Error: No room available.");
}

void calculate_total_cost(Guest guest) {
    int days = guest.num_of_days;
    float room_rate = 1000;
    guest.total_cost = days * room_rate;
}

void print_guest_info(Guest guest) {
    printf("Name: %s\n", guest.name);
    printf("Room Number: %d\n", guest.room_number);
    printf("Number of Days: %d\n", guest.num_of_days);
    printf("Total Cost: %.2f\n", guest.total_cost);
}

int main() {
    Guest guest1 = {"John Doe", 101, 3, 3000.0};
    add_guest(guest1);

    Guest guest2 = {"Jane Doe", 102, 2, 2000.0};
    add_guest(guest2);

    calculate_total_cost(guest1);
    calculate_total_cost(guest2);

    print_guest_info(guest1);
    print_guest_info(guest2);

    return 0;
}