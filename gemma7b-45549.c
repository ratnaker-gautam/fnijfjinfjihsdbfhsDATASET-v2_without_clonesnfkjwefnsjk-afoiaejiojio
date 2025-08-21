//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 10

typedef struct Guest {
    char name[50];
    int room_no;
    int num_days;
    double total_bill;
} Guest;

Guest guests[MAX_GUESTS];

void create_guest() {
    int i = 0;
    for (i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].name[0] == '\0') {
            guests[i].name[0] = 'A' + i;
            guests[i].room_no = i + 1;
            guests[i].num_days = 0;
            guests[i].total_bill = 0.0;
            return;
        }
    }
    printf("No more guests can be added.\n");
}

void calculate_bill() {
    int i = 0;
    for (i = 0; i < MAX_GUESTS; i++) {
        guests[i].total_bill = guests[i].num_days * 100.0;
    }
}

void print_guests() {
    int i = 0;
    for (i = 0; i < MAX_GUESTS; i++) {
        printf("Guest name: %s\n", guests[i].name);
        printf("Room number: %d\n", guests[i].room_no);
        printf("Number of days: %d\n", guests[i].num_days);
        printf("Total bill: %.2lf\n", guests[i].total_bill);
        printf("\n");
    }
}

int main() {
    create_guest();
    calculate_bill();
    print_guests();

    return 0;
}