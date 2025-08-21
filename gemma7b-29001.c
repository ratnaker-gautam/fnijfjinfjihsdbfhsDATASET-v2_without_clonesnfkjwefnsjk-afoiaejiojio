//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100

struct Guest {
    char name[50];
    int room_number;
    int days_stayed;
    double total_bill;
};

struct Guest guests[MAX_GUESTS];

void add_guest(char *name, int room_number, int days_stayed) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].room_number == 0) {
            strcpy(guests[i].name, name);
            guests[i].room_number = room_number;
            guests[i].days_stayed = days_stayed;
            return;
        }
    }

    printf("Error: No room available.\n");
}

void calculate_bill(int days_stayed) {
    double daily_rate = 100;
    guests[0].total_bill = daily_rate * days_stayed;
}

void print_guests() {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].room_number != 0) {
            printf("Name: %s\n", guests[i].name);
            printf("Room Number: %d\n", guests[i].room_number);
            printf("Days Stayed: %d\n", guests[i].days_stayed);
            printf("Total Bill: %.2lf\n", guests[i].total_bill);
            printf("\n");
        }
    }
}

int main() {
    add_guest("John Doe", 101, 5);
    add_guest("Jane Doe", 102, 3);
    calculate_bill(3);
    print_guests();

    return 0;
}