//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 10

typedef struct Guest {
    char name[50];
    int room_no;
    char status[50];
} Guest;

Guest guests[MAX_GUESTS];

void create_guest(char name[], int room_no, char status[]) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].status[0] == '\0') {
            strcpy(guests[i].name, name);
            guests[i].room_no = room_no;
            strcpy(guests[i].status, status);
            return;
        }
    }

    printf("Error: No more guests can be accommodated.\n");
}

void update_guest_status(int guest_no, char new_status[]) {
    if (guest_no >= 0 && guest_no < MAX_GUESTS) {
        strcpy(guests[guest_no].status, new_status);
    } else {
        printf("Error: Invalid guest number.\n");
    }
}

void list_guests() {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].status[0] != '\0') {
            printf("Name: %s, Room No: %d, Status: %s\n", guests[i].name, guests[i].room_no, guests[i].status);
        }
    }
}

int main() {
    create_guest("John Doe", 101, "Checking In");
    create_guest("Jane Doe", 102, "Checking In");
    update_guest_status(0, "Checking Out");
    list_guests();

    return 0;
}