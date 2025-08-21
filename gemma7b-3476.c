//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100

typedef struct Guest {
    char name[50];
    int room_number;
    int num_days;
    float total_cost;
} Guest;

Guest guests[MAX_GUESTS];

void add_guest() {
    Guest new_guest;
    printf("Enter your name: ");
    scanf("%s", new_guest.name);
    printf("Enter your room number: ");
    scanf("%d", &new_guest.room_number);
    printf("Enter the number of days you will be staying: ");
    scanf("%d", &new_guest.num_days);
    new_guest.total_cost = calculate_total_cost(new_guest.num_days);
    guests[MAX_GUESTS - 1] = new_guest;
}

void calculate_total_cost(int num_days) {
    float cost_per_day = 100;
    float total_cost = num_days * cost_per_day;
    return total_cost;
}

void print_guests() {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].name[0] != '\0') {
            printf("Name: %s, Room Number: %d, Number of Days: %d, Total Cost: %.2f\n", guests[i].name, guests[i].room_number, guests[i].num_days, guests[i].total_cost);
        }
    }
}

int main() {
    int choice;

    printf("Welcome to the C Hotel Management System!\n");
    printf("Please select an option:\n");
    printf("1. Add Guest\n");
    printf("2. Print Guests\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            add_guest();
            break;
        case 2:
            print_guests();
            break;
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}