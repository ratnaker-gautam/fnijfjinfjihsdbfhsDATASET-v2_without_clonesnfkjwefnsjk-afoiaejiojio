//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: creative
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

void insertGuest(char *name, int room_no, char status) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].status == '\0') {
            strcpy(guests[i].name, name);
            guests[i].room_no = room_no;
            guests[i].status = status;
            return;
        }
    }

    printf("Error: Hotel is full.\n");
}

void updateGuestStatus(int room_no, char status) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].room_no == room_no) {
            guests[i].status = status;
            return;
        }
    }

    printf("Error: Guest not found.\n");
}

void listGuests() {
    printf("Guests:\n");
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].status != '\0') {
            printf("%s in room %d, status: %c\n", guests[i].name, guests[i].room_no, guests[i].status);
        }
    }
}

int main() {
    insertGuest("John Doe", 101, 'O');
    insertGuest("Jane Doe", 102, 'C');
    insertGuest("Peter Pan", 103, 'R');

    updateGuestStatus(101, 'A');

    listGuests();

    return 0;
}