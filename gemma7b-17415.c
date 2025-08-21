//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_GUESTS 10

typedef struct Guest {
    char name[20];
    int room_no;
    char status;
} Guest;

Guest guests[MAX_GUESTS];

void initializeGuests() {
    for (int i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = '\0';
        guests[i].room_no = 0;
        guests[i].status = 'O';
    }
}

void addGuest(char *name, int room_no) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].name[0] == '\0') {
            strcpy(guests[i].name, name);
            guests[i].room_no = room_no;
            guests[i].status = 'A';
            return;
        }
    }

    printf("Error: No room available.\n");
}

void listGuests() {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].name[0] != '\0') {
            printf("%s in room %d, status: %c\n", guests[i].name, guests[i].room_no, guests[i].status);
        }
    }
}

int main() {
    initializeGuests();

    addGuest("John Doe", 101);
    addGuest("Jane Doe", 102);
    addGuest("Peter Pan", 103);

    listGuests();

    return 0;
}