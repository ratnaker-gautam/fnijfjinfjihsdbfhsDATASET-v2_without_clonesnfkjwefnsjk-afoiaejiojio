//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 10

typedef struct Guest {
    char name[50];
    int room_no;
    char status;
} Guest;

Guest guests[MAX_GUESTS];

void create_guest(char *name, int room_no, char status) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].status == '\0') {
            strcpy(guests[i].name, name);
            guests[i].room_no = room_no;
            guests[i].status = status;
            return;
        }
    }

    printf("Error: No more guests can be accommodated.\n");
}

void check_in(char *name) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            guests[i].status = 'O';
            printf("Welcome, %s, to room %d.\n", guests[i].name, guests[i].room_no);
            return;
        }
    }

    printf("Error: Guest not found.\n");
}

void check_out(char *name) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            guests[i].status = 'F';
            printf("Thank you for your stay, %s.\n", guests[i].name);
            return;
        }
    }

    printf("Error: Guest not found.\n");
}

int main() {
    create_guest("John Doe", 101, 'O');
    create_guest("Jane Doe", 102, 'O');
    create_guest("Peter Pan", 103, 'F');

    check_in("John Doe");
    check_out("Jane Doe");

    return 0;
}