//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define MAX_GUESTS 10

typedef struct Guest {
    char name[50];
    int room_number;
    int num_days;
    float total_cost;
} Guest;

Guest guests[MAX_GUESTS];

void calculate_total_cost(Guest *guest) {
    int days = guest->num_days;
    float room_rate = 1000;
    guest->total_cost = days * room_rate;
}

void check_in(Guest *guest) {
    printf("Welcome, %s! Please take your room key and enjoy your stay at the Hotel XYZ.\n", guest->name);
    printf("Your room number is: %d\n", guest->room_number);
}

void check_out(Guest *guest) {
    printf("Thank you for staying at Hotel XYZ, %s. We hope you enjoyed your stay.\n", guest->name);
    printf("Your total cost is: $%.2f\n", guest->total_cost);
}

int main() {
    int i = 0;
    for (i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = '\0';
        guests[i].room_number = 0;
        guests[i].num_days = 0;
        guests[i].total_cost = 0.0f;
    }

    Guest new_guest;
    new_guest.name[0] = 'A';
    new_guest.room_number = 101;
    new_guest.num_days = 3;

    calculate_total_cost(&new_guest);
    check_in(&new_guest);
    check_out(&new_guest);

    return 0;
}