//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100

typedef struct {
    int roomNumber;
    char roomType[20];
    int isBooked;
} Room;

typedef struct {
    int guestId;
    char name[50];
    char contact[15];
    int roomAllocated;
} Guest;

Room rooms[MAX_ROOMS];
Guest guests[MAX_GUESTS];
int roomCount = 0;
int guestCount = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        if (i % 2 == 0) {
            strcpy(rooms[i].roomType, "Single");
        } else {
            strcpy(rooms[i].roomType, "Double");
        }
        rooms[i].isBooked = 0;
    }
    roomCount = MAX_ROOMS;
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    printf("Room Number | Room Type | Status\n");
    printf("------------------------------------\n");
    for (int i = 0; i < roomCount; i++) {
        if (!rooms[i].isBooked) {
            printf("%11d | %9s | Available\n", rooms[i].roomNumber, rooms[i].roomType);
        }
    }
    printf("------------------------------------\n");
}

void bookRoom() {
    int guestId;
    printf("Enter Guest ID: ");
    scanf("%d", &guestId);
    for (int i = 0; i < guestCount; i++) {
        if (guests[i].guestId == guestId) {
            int roomNumber;
            printf("Enter Room Number to book: ");
            scanf("%d", &roomNumber);
            if (roomNumber > 0 && roomNumber <= MAX_ROOMS && !rooms[roomNumber - 1].isBooked) {
                rooms[roomNumber - 1].isBooked = 1;
                guests[i].roomAllocated = roomNumber;
                printf("Room %d successfully booked for %s.\n", roomNumber, guests[i].name);
            } else {
                printf("Room is either invalid or already booked.\n");
            }
            return;
        }
    }
    printf("Guest not found!\n");
}

void addGuest() {
    if (guestCount >= MAX_GUESTS) {
        printf("Guest limit reached. Cannot add more guests.\n");
        return;
    }
    printf("Enter Guest ID: ");
    scanf("%d", &guests[guestCount].guestId);
    printf("Enter Guest Name: ");
    scanf("%s", guests[guestCount].name);
    printf("Enter Guest Contact: ");
    scanf("%s", guests[guestCount].contact);
    guests[guestCount].roomAllocated = 0;
    guestCount++;
    printf("Guest added successfully!\n");
}

void displayGuests() {
    printf("\nRegistered Guests:\n");
    printf("ID | Name            | Contact        | Room Allocated\n");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < guestCount; i++) {
        printf("%2d | %-15s | %-14s | ", guests[i].guestId, guests[i].name, guests[i].contact);
        if (guests[i].roomAllocated > 0) {
            printf("%d\n", guests[i].roomAllocated);
        } else {
            printf("Not Allocated\n");
        }
    }
    printf("----------------------------------------------------\n");
}

void checkoutGuest() {
    int guestId;
    printf("Enter Guest ID for checkout: ");
    scanf("%d", &guestId);
    for (int i = 0; i < guestCount; i++) {
        if (guests[i].guestId == guestId) {
            if (guests[i].roomAllocated > 0) {
                rooms[guests[i].roomAllocated - 1].isBooked = 0;
                guests[i].roomAllocated = 0;
                printf("Checkout successful for %s.\n", guests[i].name);
            } else {
                printf("Guest has no room allocated.\n");
            }
            return;
        }
    }
    printf("Guest not found!\n");
}

int main() {
    int choice;
    initializeRooms();
    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Add Guest\n");
        printf("2. Display Guests\n");
        printf("3. Book Room\n");
        printf("4. Display Rooms\n");
        printf("5. Checkout Guest\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: addGuest(); break;
            case 2: displayGuests(); break;
            case 3: bookRoom(); break;
            case 4: displayRooms(); break;
            case 5: checkoutGuest(); break;
            case 6: exit(0);
            default: printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}