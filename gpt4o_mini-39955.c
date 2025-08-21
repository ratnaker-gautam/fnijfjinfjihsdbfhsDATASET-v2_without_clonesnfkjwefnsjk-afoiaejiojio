//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100

typedef struct {
    int roomNumber;
    int isAvailable;
    int guestId;
} Room;

typedef struct {
    int id;
    char name[50];
    char contact[15];
} Guest;

Room rooms[MAX_ROOMS];
Guest guests[MAX_GUESTS];
int totalRooms = 0;
int totalGuests = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isAvailable = 1; // All rooms are initially available
        rooms[i].guestId = -1; // No guest is assigned
    }
    totalRooms = MAX_ROOMS;
}

void addGuest() {
    if (totalGuests >= MAX_GUESTS) {
        printf("Cannot add more guests!\n");
        return;
    }
    Guest newGuest;
    newGuest.id = totalGuests + 1;
    printf("Enter guest name: ");
    scanf("%s", newGuest.name);
    printf("Enter guest contact number: ");
    scanf("%s", newGuest.contact);
    guests[totalGuests] = newGuest;
    totalGuests++;
    printf("Guest added successfully!\n");
}

void displayGuests() {
    printf("\nList of Guests:\n");
    for (int i = 0; i < totalGuests; i++) {
        printf("ID: %d, Name: %s, Contact: %s\n", guests[i].id, guests[i].name, guests[i].contact);
    }
}

void checkIn() {
    int guestId, roomId;
    printf("Enter guest ID to check in: ");
    scanf("%d", &guestId);
    printf("Enter room number to check in: ");
    scanf("%d", &roomId);

    if (guestId < 1 || guestId > totalGuests) {
        printf("Invalid guest ID!\n");
        return;
    }
    if (roomId < 1 || roomId > totalRooms || !rooms[roomId - 1].isAvailable) {
        printf("Room is not available or invalid room number!\n");
        return;
    }

    rooms[roomId - 1].isAvailable = 0; // Mark room as unavailable
    rooms[roomId - 1].guestId = guestId; // Assign guest to room
    printf("Check-in successful for guest %s in room %d!\n", guests[guestId - 1].name, roomId);
}

void checkOut() {
    int roomId;
    printf("Enter room number to check out: ");
    scanf("%d", &roomId);

    if (roomId < 1 || roomId > totalRooms || rooms[roomId - 1].isAvailable) {
        printf("Room is not occupied or invalid room number!\n");
        return;
    }

    printf("Guest %s checked out from room %d!\n", 
        guests[rooms[roomId - 1].guestId - 1].name, roomId);
    rooms[roomId - 1].isAvailable = 1; // Mark room as available
    rooms[roomId - 1].guestId = -1; // Remove guest from room
}

void displayRooms() {
    printf("\nRoom Status:\n");
    for (int i = 0; i < totalRooms; i++) {
        printf("Room Number: %d, Status: %s\n", 
            rooms[i].roomNumber, rooms[i].isAvailable ? "Available" : "Occupied");
    }
}

int main() {
    initializeRooms();
    int choice;

    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Add Guest\n");
        printf("2. Display Guests\n");
        printf("3. Check In\n");
        printf("4. Check Out\n");
        printf("5. Display Room Status\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addGuest();
                break;
            case 2:
                displayGuests();
                break;
            case 3:
                checkIn();
                break;
            case 4:
                checkOut();
                break;
            case 5:
                displayRooms();
                break;
            case 6:
                printf("Exiting the system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}