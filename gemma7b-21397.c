//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100

typedef struct Guest {
    char name[50];
    int room_number;
    char email[50];
    int days_stayed;
    float total_cost;
} Guest;

Guest guests[MAX_GUESTS];

void add_guest() {
    Guest new_guest;

    printf("Enter your name: ");
    scanf("%s", new_guest.name);

    printf("Enter your room number: ");
    scanf("%d", &new_guest.room_number);

    printf("Enter your email address: ");
    scanf("%s", new_guest.email);

    printf("Enter the number of days you will be staying: ");
    scanf("%d", &new_guest.days_stayed);

    new_guest.total_cost = calculate_cost(new_guest.days_stayed);

    guests[MAX_GUESTS - 1] = new_guest;
}

void calculate_cost(int days_stayed) {
    float cost_per_day = 100;
    float total_cost = days_stayed * cost_per_day;

    return total_cost;
}

void print_guests() {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].name[0] != '\0') {
            printf("Name: %s\n", guests[i].name);
            printf("Room Number: %d\n", guests[i].room_number);
            printf("Email Address: %s\n", guests[i].email);
            printf("Days Stayed: %d\n", guests[i].days_stayed);
            printf("Total Cost: %.2f\n", guests[i].total_cost);
            printf("\n");
        }
    }
}

int main() {
    add_guest();
    add_guest();
    print_guests();

    return 0;
}