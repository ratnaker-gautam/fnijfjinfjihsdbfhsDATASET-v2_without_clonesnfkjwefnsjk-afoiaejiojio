//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_GUESTS 10

typedef struct Guest {
    char name[50];
    int room_no;
    char status[50];
} Guest;

Guest guests[MAX_GUESTS];

void create_guest(char *name, int room_no, char *status) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].room_no == 0) {
            strcpy(guests[i].name, name);
            guests[i].room_no = room_no;
            strcpy(guests[i].status, status);
            return;
        }
    }

    printf("Error: No room available.\n");
}

void check_in(char *name) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            strcpy(guests[i].status, "Occupied");
            printf("Welcome, %s. Your room number is %d.\n", guests[i].name, guests[i].room_no);
            return;
        }
    }

    printf("Error: Guest not found.\n");
}

void check_out(char *name) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            strcpy(guests[i].status, "Available");
            printf("Thank you for your stay, %s. Have a nice day.\n", guests[i].name);
            return;
        }
    }

    printf("Error: Guest not found.\n");
}

int main() {
    create_guest("John Doe", 101, "Occupied");
    create_guest("Jane Doe", 102, "Available");
    create_guest("Peter Pan", 103, "Occupied");

    check_in("John Doe");
    check_out("Peter Pan");

    return 0;
}