//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

#define MAX_GUESTS 10

struct Guest {
    char name[50];
    int room_num;
    float balance;
};

struct Guest guests[MAX_GUESTS];

void add_guest(char name[], int room_num, float balance) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].room_num == 0) {
            strcpy(guests[i].name, name);
            guests[i].room_num = room_num;
            guests[i].balance = balance;
            return;
        }
    }

    printf("Error: No available rooms.\n");
}

void check_in(char name[]) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            printf("Welcome, %s. Your room number is %d.\n", guests[i].name, guests[i].room_num);
            return;
        }
    }

    printf("Error: Guest not found.\n");
}

void check_out(char name[]) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            guests[i].room_num = 0;
            printf("Goodbye, %s. See you again.\n", guests[i].name);
            return;
        }
    }

    printf("Error: Guest not found.\n");
}

void view_guests() {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].room_num != 0) {
            printf("Name: %s, Room Number: %d, Balance: %.2f\n", guests[i].name, guests[i].room_num, guests[i].balance);
        }
    }
}

int main() {
    add_guest("John Doe", 101, 100.0);
    add_guest("Jane Doe", 102, 200.0);
    add_guest("Peter Pan", 103, 300.0);

    check_in("John Doe");
    check_out("Jane Doe");
    view_guests();

    return 0;
}