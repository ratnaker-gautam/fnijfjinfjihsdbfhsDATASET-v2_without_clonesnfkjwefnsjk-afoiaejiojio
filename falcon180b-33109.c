//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 1000
#define MAX_BOOKINGS 10000

typedef struct {
    int roomNumber;
    char guestName[50];
    int nightsStayed;
} Booking;

typedef struct {
    int roomNumber;
    int isAvailable;
} Room;

Room rooms[MAX_ROOMS];
Booking bookings[MAX_BOOKINGS];
int numRooms, numBookings;

void initialize() {
    numRooms = 0;
    numBookings = 0;

    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isAvailable = 1;
    }
}

int getAvailableRoom() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isAvailable) {
            rooms[i].isAvailable = 0;
            return i + 1;
        }
    }
    return -1;
}

void checkIn(int roomNumber, char guestName[], int nightsStayed) {
    int index = getAvailableRoom();

    if (index!= -1) {
        rooms[index - 1].isAvailable = 0;
        bookings[numBookings].roomNumber = index;
        strcpy(bookings[numBookings].guestName, guestName);
        bookings[numBookings].nightsStayed = nightsStayed;
        numBookings++;
    } else {
        printf("No rooms available.\n");
    }
}

void checkOut(int roomNumber) {
    int index = -1;

    for (int i = 0; i < numBookings; i++) {
        if (bookings[i].roomNumber == roomNumber) {
            index = i;
            break;
        }
    }

    if (index!= -1) {
        rooms[bookings[index].roomNumber - 1].isAvailable = 1;
        printf("Guest %s has checked out of room %d.\n", bookings[index].guestName, bookings[index].roomNumber);
    } else {
        printf("Room not found.\n");
    }
}

void displayBookings() {
    printf("Bookings:\n");

    for (int i = 0; i < numBookings; i++) {
        printf("%d: Guest %s staying for %d nights in room %d\n", i + 1, bookings[i].guestName, bookings[i].nightsStayed, bookings[i].roomNumber);
    }
}

int main() {
    initialize();

    int choice;

    while (1) {
        printf("1. Check-in\n2. Check-out\n3. Display bookings\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char guestName[50];
            int nightsStayed;

            printf("Enter guest name: ");
            scanf("%s", guestName);

            printf("Enter number of nights staying: ");
            scanf("%d", &nightsStayed);

            checkIn(getAvailableRoom(), guestName, nightsStayed);
            break;

        case 2:
            int roomNumber;

            printf("Enter room number: ");
            scanf("%d", &roomNumber);

            checkOut(roomNumber);
            break;

        case 3:
            displayBookings();
            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}