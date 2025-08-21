//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 10

typedef struct Guest {
    char name[50];
    int room_no;
    int num_of_days;
    double total_cost;
} Guest;

Guest guests[MAX_GUESTS];

void calculate_total_cost(Guest *guest) {
    int num_of_days = guest->num_of_days;
    double room_rate = 1000; // Assuming a room rate of $1000 per day
    guest->total_cost = num_of_days * room_rate;
}

void check_in(Guest *guest) {
    printf("Welcome, %s! Please take your seat in room %d.\n", guest->name, guest->room_no);
}

void check_out(Guest *guest) {
    printf("Thank you for staying at the hotel, %s. Your total cost is $%.2f.\n", guest->name, guest->total_cost);
}

int main() {
    int i = 0;

    // Create and initialize guests
    for (i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = '\0';
        guests[i].room_no = 0;
        guests[i].num_of_days = 0;
        guests[i].total_cost = 0.0;
    }

    // Check in a guest
    Guest guest1;
    strcpy(guest1.name, "John Doe");
    guest1.room_no = 101;
    guest1.num_of_days = 3;

    calculate_total_cost(&guest1);
    check_in(&guest1);

    // Check out a guest
    Guest guest2;
    strcpy(guest2.name, "Jane Doe");
    guest2.room_no = 102;
    guest2.num_of_days = 2;

    calculate_total_cost(&guest2);
    check_out(&guest2);

    return 0;
}