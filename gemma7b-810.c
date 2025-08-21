//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define MAX_GUESTS 100

typedef struct Guest {
    char name[50];
    int room_number;
    int number_of_days;
    float total_cost;
} Guest;

Guest guests[MAX_GUESTS];

void calculate_total_cost(Guest *guest) {
    int days = guest->number_of_days;
    float room_rate = 1000; // Replace with actual room rate logic
    guest->total_cost = days * room_rate;
}

void check_in(Guest *guest) {
    printf("Welcome, %s! Please proceed to your room: %d.\n", guest->name, guest->room_number);
}

void check_out(Guest *guest) {
    printf("Thank you for your stay, %s. We hope you enjoyed your time at the hotel.\n", guest->name);
}

int main() {
    int i = 0;
    for (i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = '\0';
        guests[i].room_number = 0;
        guests[i].number_of_days = 0;
        guests[i].total_cost = 0.0f;
    }

    Guest *guest = &guests[0];

    // Check in
    check_in(guest);

    // Calculate total cost
    calculate_total_cost(guest);

    // Check out
    check_out(guest);

    return 0;
}