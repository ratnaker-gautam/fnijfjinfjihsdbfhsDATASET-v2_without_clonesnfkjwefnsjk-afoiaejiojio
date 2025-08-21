//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 10

typedef struct Guest {
    char name[50];
    int room_no;
    float balance;
} Guest;

Guest guests[MAX_GUESTS];

void add_guest(char name[], int room_no, float balance) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].room_no == 0) {
            strcpy(guests[i].name, name);
            guests[i].room_no = room_no;
            guests[i].balance = balance;
            return;
        }
    }

    printf("Error: No room available");
}

void check_balance(char name[]) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            printf("Balance: %.2f", guests[i].balance);
            return;
        }
    }

    printf("Guest not found");
}

void checkout(char name) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            guests[i].room_no = 0;
            printf("Checkout successful");
            return;
        }
    }

    printf("Guest not found");
}

int main() {
    add_guest("John Doe", 101, 1000.0);
    add_guest("Jane Doe", 102, 2000.0);
    check_balance("John Doe");
    checkout("Jane Doe");
    check_balance("John Doe");

    return 0;
}