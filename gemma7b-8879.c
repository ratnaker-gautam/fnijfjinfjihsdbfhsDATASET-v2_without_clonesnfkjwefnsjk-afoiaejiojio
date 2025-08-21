//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 10

typedef struct Guest {
    char name[20];
    int room_no;
    char status;
} Guest;

Guest guests[MAX_GUESTS];

void create_guest(char *name, int room_no) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].status == '\0') {
            strcpy(guests[i].name, name);
            guests[i].room_no = room_no;
            guests[i].status = 'O';
            return;
        }
    }

    printf("Error: No more guests can be accommodated.\n");
}

void check_in(char *name) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            guests[i].status = 'C';
            printf("Welcome, %s. Please enjoy your stay in room %d.\n", guests[i].name, guests[i].room_no);
            return;
        }
    }

    printf("Error: Guest not found.\n");
}

void check_out(char *name) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            guests[i].status = 'F';
            printf("Thank you for your stay, %s. We hope you enjoyed your time.\n", guests[i].name);
            return;
        }
    }

    printf("Error: Guest not found.\n");
}

int main() {
    create_guest("John Doe", 101);
    create_guest("Jane Doe", 102);
    create_guest("Peter Pan", 103);

    check_in("John Doe");
    check_out("Jane Doe");

    return 0;
}