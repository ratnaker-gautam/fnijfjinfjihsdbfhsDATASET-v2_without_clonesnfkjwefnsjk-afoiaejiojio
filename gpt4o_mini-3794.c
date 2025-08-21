//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LEN 50

typedef struct {
    int roomNumber;
    int isBooked;
    char guestName[NAME_LEN];
} Room;

Room hotel[MAX_ROOMS];

void initializeHotel() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isBooked = 0; // 0 means available, 1 means booked
        strcpy(hotel[i].guestName, ""); // No guest by default
    }
}

void displayRooms() {
    printf("\nRoom Number | Status   | Guest Name\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("   %2d       | %s | %s\n", 
                hotel[i].roomNumber, 
                hotel[i].isBooked ? "Booked" : "Available", 
                hotel[i].isBooked ? hotel[i].guestName : "N/A");
    }
    printf("-----------------------------------------\n");
}

void checkIn() {
    int roomNumber;
    char guest[NAME_LEN];
    
    printf("Enter room number for check-in (1 to %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if(roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if(hotel[roomNumber - 1].isBooked) {
        printf("Room %d is already booked!\n", roomNumber);
        return;
    }

    printf("Enter guest name: ");
    scanf(" %[^\n]", guest);
    
    hotel[roomNumber - 1].isBooked = 1;
    strcpy(hotel[roomNumber - 1].guestName, guest);
    
    printf("Check-in successful for %s in room %d!\n", guest, roomNumber);
}

void checkOut() {
    int roomNumber;

    printf("Enter room number for check-out (1 to %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);

    if(roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if(!hotel[roomNumber - 1].isBooked) {
        printf("Room %d is not booked!\n", roomNumber);
        return;
    }

    printf("Guest %s has checked out from room %d!\n", hotel[roomNumber - 1].guestName, roomNumber);
    hotel[roomNumber - 1].isBooked = 0;
    strcpy(hotel[roomNumber - 1].guestName, "");
}

void searchRoom() {
    char guest[NAME_LEN];
    
    printf("Enter guest name to search: ");
    scanf(" %[^\n]", guest);
    
    int found = 0;
    for (int i = 0; i < MAX_ROOMS; i++) {
        if(hotel[i].isBooked && strcmp(hotel[i].guestName, guest) == 0) {
            printf("Room %d is booked by %s.\n", hotel[i].roomNumber, guest);
            found = 1;
            break;
        }
    }
    if(!found) {
        printf("No booking found for guest %s!\n", guest);
    }
}

void displayMenu() {
    printf("\n--------- Hotel Management System ---------\n");
    printf("1. Check-In\n");
    printf("2. Check-Out\n");
    printf("3. Display Rooms\n");
    printf("4. Search Room by Guest Name\n");
    printf("5. Exit\n");
    printf("-------------------------------------------\n");
}

int main() {
    int choice;
    initializeHotel();
    
    do {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: checkIn(); break;
            case 2: checkOut(); break;
            case 3: displayRooms(); break;
            case 4: searchRoom(); break;
            case 5: printf("Exiting the system. Goodbye!\n"); break;
            default: printf("Invalid choice! Please choose again.\n");
        }
    } while(choice != 5);
    
    return 0;
}