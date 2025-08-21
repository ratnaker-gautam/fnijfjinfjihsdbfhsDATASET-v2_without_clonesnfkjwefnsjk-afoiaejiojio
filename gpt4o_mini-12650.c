//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 50

typedef struct {
    char name[50];
    char id[20];
    int roomNumber;
    int days;
} Guest;

typedef struct {
    int roomNumber;
    int isAvailable;
} Room;

Guest guests[MAX_GUESTS];
Room rooms[MAX_ROOMS];

int guestCount = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isAvailable = 1; // all rooms are available initially
    }
}

void addGuest() {
    if (guestCount >= MAX_GUESTS) {
        printf("Max guests limit reached!\n");
        return;
    }
    
    Guest newGuest;
    printf("Enter Guest Name: ");
    scanf(" %[^\n]s", newGuest.name);
    printf("Enter Guest ID: ");
    scanf("%s", newGuest.id);
    
    // Find an available room
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isAvailable) {
            newGuest.roomNumber = rooms[i].roomNumber;
            newGuest.days = 0; // Initialize days to 0
            guests[guestCount++] = newGuest;
            rooms[i].isAvailable = 0; // Mark room as occupied
            printf("Guest added successfully!\nRoom Number: %d\n", newGuest.roomNumber);
            return;
        }
    }
    
    printf("No available rooms!\n");
}

void displayGuests() {
    if (guestCount == 0) {
        printf("No guests currently checked in.\n");
        return;
    }
    
    printf("List of Guests:\n");
    printf("%-20s %-20s %-10s %-10s\n", "Name", "ID", "Room", "Days");
    for (int i = 0; i < guestCount; i++) {
        printf("%-20s %-20s %-10d %-10d\n", guests[i].name, guests[i].id, guests[i].roomNumber, guests[i].days);
    }
}

void checkOutGuest() {
    char id[20];
    printf("Enter Guest ID to checkout: ");
    scanf("%s", id);
    
    for (int i = 0; i < guestCount; i++) {
        if (strcmp(guests[i].id, id) == 0) {
            printf("Checking out %s from Room %d.\n", guests[i].name, guests[i].roomNumber);
            rooms[guests[i].roomNumber - 1].isAvailable = 1; // Mark the room as available
            for (int j = i; j < guestCount - 1; j++) {
                guests[j] = guests[j + 1]; // Shift guests left
            }
            guestCount--;
            return;
        }
    }
    printf("Guest ID not found!\n");
}

void displayRoomAvailability() {
    printf("Room Availability:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: %s\n", rooms[i].roomNumber, rooms[i].isAvailable ? "Available" : "Occupied");
    }
}

void menu() {
    int choice;
    
    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Add Guest\n");
        printf("2. Display Guests\n");
        printf("3. Check-out Guest\n");
        printf("4. Display Room Availability\n");
        printf("5. Exit\n");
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
                checkOutGuest();
                break;
            case 4:
                displayRoomAvailability();
                break;
            case 5:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid option, please try again.\n");
        }
    }
}

int main() {
    initializeRooms();
    menu();
    
    return 0;
}