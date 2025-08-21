//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define ROOM_NO 101
#define MAX_GUESTS 2

typedef struct Guest {
    char name[20];
    int roomNo;
    int numGuests;
} Guest;

Guest guests[ROOM_NO];

int main() {
    int i, roomNo, numGuests, choice;
    char name[20];

    for (i = 0; i < ROOM_NO; i++) {
        guests[i].roomNo = i + 1;
        guests[i].numGuests = 0;
    }

    printf("Enter room number: ");
    scanf("%d", &roomNo);

    printf("Enter number of guests: ");
    scanf("%d", &numGuests);

    if (numGuests > MAX_GUESTS) {
        printf("Error: Number of guests exceeding limit.\n");
    } else {
        for (i = 0; i < numGuests; i++) {
            printf("Enter guest name: ");
            scanf("%s", name);

            guests[roomNo - 1].numGuests++;
            strcpy(guests[roomNo - 1].name, name);
        }

        printf("Guests booked: \n");
        for (i = 0; i < ROOM_NO; i++) {
            if (guests[i].numGuests > 0) {
                printf("Room No: %d, Guest Name: %s, Number of Guests: %d\n", guests[i].roomNo, guests[i].name, guests[i].numGuests);
            }
        }
    }

    return 0;
}