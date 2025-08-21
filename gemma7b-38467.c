//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_GUESTS 100

typedef struct Guest {
    char name[50];
    int room_no;
    char type;
    int days;
    float total_cost;
} Guest;

Guest guests[MAX_GUESTS];

void add_guest(char name[], int room_no, char type, int days) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].room_no == 0) {
            strcpy(guests[i].name, name);
            guests[i].room_no = room_no;
            guests[i].type = type;
            guests[i].days = days;
            guests[i].total_cost = 0;
            return;
        }
    }

    printf("Error: No more rooms available.\n");
}

void calculate_cost(int days) {
    int cost_per_day = 0;

    switch (days) {
        case 1:
            cost_per_day = 100;
            break;
        case 2:
            cost_per_day = 80;
            break;
        case 3:
            cost_per_day = 60;
            break;
        case 4:
            cost_per_day = 40;
            break;
        default:
            cost_per_day = 20;
            break;
    }

    guests[0].total_cost = cost_per_day * days;
}

void print_guests() {
    printf("Guests:\n");
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].name[0] != '\0') {
            printf("Name: %s, Room No: %d, Type: %c, Days: %d, Total Cost: %.2f\n", guests[i].name, guests[i].room_no, guests[i].type, guests[i].days, guests[i].total_cost);
        }
    }
}

int main() {
    add_guest("John Doe", 101, 'A', 2);
    add_guest("Jane Doe", 102, 'B', 3);
    add_guest("Peter Pan", 103, 'A', 4);

    calculate_cost(2);
    print_guests();

    return 0;
}