//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define MAX_GUESTS 10

struct guest_record {
    char name[50];
    int room_number;
    int num_of_days;
    float total_cost;
};

struct guest_record guests[MAX_GUESTS];

void calculate_total_cost(int room_number, int num_of_days) {
    switch (room_number) {
        case 1:
            guests[room_number].total_cost = num_of_days * 1000;
            break;
        case 2:
            guests[room_number].total_cost = num_of_days * 1500;
            break;
        case 3:
            guests[room_number].total_cost = num_of_days * 2000;
            break;
        default:
            printf("Error: Invalid room number.");
            break;
    }
}

void print_guest_record() {
    printf("Guest Records:\n");
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].name[0] != '\0') {
            printf("Name: %s\n", guests[i].name);
            printf("Room Number: %d\n", guests[i].room_number);
            printf("Number of Days: %d\n", guests[i].num_of_days);
            printf("Total Cost: %.2f\n", guests[i].total_cost);
            printf("\n");
        }
    }
}

int main() {
    int room_number;
    int num_of_days;
    char name[50];

    // Calculate total cost for a guest
    calculate_total_cost(1, 5);
    calculate_total_cost(2, 3);

    // Print guest records
    print_guest_record();

    return 0;
}