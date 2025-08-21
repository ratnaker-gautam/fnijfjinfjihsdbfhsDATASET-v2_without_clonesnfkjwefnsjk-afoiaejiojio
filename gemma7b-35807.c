//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100

typedef struct guest {
    char name[50];
    int room_number;
    int days_stayed;
    float total_cost;
} guest_t;

guest_t guests[MAX_GUESTS];

void add_guest(char name[], int room_number, int days_stayed) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].room_number == 0) {
            strcpy(guests[i].name, name);
            guests[i].room_number = room_number;
            guests[i].days_stayed = days_stayed;
            guests[i].total_cost = 0.0;
            return;
        }
    }

    printf("Error: No room available.\n");
}

void calculate_total_cost(int days_stayed) {
    int rate = 100; // $100 per night
    guests[0].total_cost = rate * days_stayed;
}

void check_in(char name[]) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            printf("Welcome, %s! Your room number is %d.\n", guests[i].name, guests[i].room_number);
            return;
        }
    }

    printf("Error: Guest not found.\n");
}

void check_out(char name[]) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            printf("Thank you for your stay, %s. Your total cost is $%.2f.\n", guests[i].name, guests[i].total_cost);
            guests[i].room_number = 0;
            return;
        }
    }

    printf("Error: Guest not found.\n");
}

int main() {
    add_guest("John Doe", 101, 5);
    add_guest("Jane Doe", 102, 3);
    add_guest("Peter Pan", 103, 2);

    calculate_total_cost(5);

    check_in("John Doe");
    check_out("Jane Doe");

    return 0;
}