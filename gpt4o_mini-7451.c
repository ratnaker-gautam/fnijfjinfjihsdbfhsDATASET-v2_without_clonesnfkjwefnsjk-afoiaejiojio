//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100

typedef struct {
    int roomNumber;
    char type[20];   // e.g., "Single", "Double", "Suite"
    float price;
    int isBooked;    // 0 for available, 1 for booked
} Room;

typedef struct {
    char name[50];
    char phone[15];
    int roomNumber;
} Guest;

Room rooms[MAX_ROOMS];
Guest guests[MAX_ROOMS];
int roomCount = 0;
int guestCount = 0;

void initializeRooms() {
    for(int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        if (i % 3 == 0) {
            strcpy(rooms[i].type, "Single");
            rooms[i].price = 50.0;
        } else if (i % 3 == 1) {
            strcpy(rooms[i].type, "Double");
            rooms[i].price = 100.0;
        } else {
            strcpy(rooms[i].type, "Suite");
            rooms[i].price = 150.0;
        }
        rooms[i].isBooked = 0;
    }
    roomCount = MAX_ROOMS;
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    for(int i = 0; i < roomCount; i++) {
        if (rooms[i].isBooked == 0) {
            printf("Room Number: %d, Type: %s, Price: %.2f\n", rooms[i].roomNumber, rooms[i].type, rooms[i].price);
        }
    }
}

void bookRoom() {
    int roomNumber;
    char guestName[50], guestPhone[15];
    
    displayRooms();
    printf("Enter Room Number to Book: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > roomCount || rooms[roomNumber - 1].isBooked) {
        printf("Invalid Room Number or Room already booked!\n");
        return;
    }
    
    printf("Enter Guest Name: ");
    scanf("%s", guestName);
    printf("Enter Guest Phone: ");
    scanf("%s", guestPhone);
    
    rooms[roomNumber - 1].isBooked = 1;
    strcpy(guests[guestCount].name, guestName);
    strcpy(guests[guestCount].phone, guestPhone);
    guests[guestCount].roomNumber = roomNumber;
    guestCount++;
    
    printf("Room %d booked successfully for %s.\n", roomNumber, guestName);
}

void checkoutRoom() {
    int roomNumber;
    printf("Enter Room Number to Checkout: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > roomCount || !rooms[roomNumber - 1].isBooked) {
        printf("Invalid Room Number or Room not booked!\n");
        return;
    }
    
    rooms[roomNumber - 1].isBooked = 0;
    printf("Room %d checked out successfully.\n", roomNumber);
}

void viewGuests() {
    printf("\nList of Guests:\n");
    for(int i = 0; i < guestCount; i++) {
        printf("Name: %s, Phone: %s, Room Number: %d\n", guests[i].name, guests[i].phone, guests[i].roomNumber);
    }
}

int main() {
    int choice;
    initializeRooms();

    while(1) {
        printf("\nHotel Management System\n");
        printf("1. Display Rooms\n");
        printf("2. Book Room\n");
        printf("3. Checkout Room\n");
        printf("4. View Guests\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: displayRooms(); break;
            case 2: bookRoom(); break;
            case 3: checkoutRoom(); break;
            case 4: viewGuests(); break;
            case 5: exit(0);
            default: printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}