//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 10

typedef struct Guest {
    char name[50];
    int room_no;
    char status[20];
} Guest;

Guest guests[MAX_GUESTS];

void initializeGuests() {
    for (int i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = '\0';
        guests[i].room_no = 0;
        guests[i].status[0] = '\0';
    }
}

void addGuest(char *name, int room_no, char *status) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].name[0] == '\0') {
            strcpy(guests[i].name, name);
            guests[i].room_no = room_no;
            strcpy(guests[i].status, status);
            return;
        }
    }

    printf("Error: No room available.\n");
}

void displayGuests() {
    printf("Guests:\n");
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].name[0] != '\0') {
            printf("Name: %s, Room No: %d, Status: %s\n", guests[i].name, guests[i].room_no, guests[i].status);
        }
    }
}

int main() {
    initializeGuests();

    addGuest("John Doe", 101, "Occupied");
    addGuest("Jane Doe", 102, "Available");
    addGuest("Peter Pan", 103, "Occupied");

    displayGuests();

    return 0;
}