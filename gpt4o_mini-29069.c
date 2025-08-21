//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_GUESTS 100

typedef struct {
    int roomNumber;
    int isAvailable;
    char guestName[50];
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for(int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isAvailable = 1; // All rooms are initially available
        strcpy(hotelRooms[i].guestName, "");
    }
}

void displayRooms() {
    printf("\nRoom Number\tStatus\tGuest Name\n");
    for(int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t%s\n", hotelRooms[i].roomNumber, 
               hotelRooms[i].isAvailable ? "Available" : "Booked", 
               hotelRooms[i].isAvailable ? "N/A" : hotelRooms[i].guestName);
    }
}

void bookRoom(int roomNumber, const char* guestName) {
    if(roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }
    if(hotelRooms[roomNumber - 1].isAvailable) {
        hotelRooms[roomNumber - 1].isAvailable = 0;
        strncpy(hotelRooms[roomNumber - 1].guestName, guestName, sizeof(hotelRooms[roomNumber - 1].guestName) - 1);
        printf("Room %d successfully booked for %s.\n", roomNumber, guestName);
    } else {
        printf("Room %d is already booked.\n", roomNumber);
    }
}

void checkAvailability() {
    int roomNumber;
    printf("Enter the room number you want to check: ");
    scanf("%d", &roomNumber);
    if(roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }
    if(hotelRooms[roomNumber - 1].isAvailable) {
        printf("Room %d is available.\n", roomNumber);
    } else {
        printf("Room %d is booked by %s.\n", roomNumber, hotelRooms[roomNumber - 1].guestName);
    }
}

void cancelReservation(int roomNumber) {
    if(roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }
    if(!hotelRooms[roomNumber - 1].isAvailable) {
        hotelRooms[roomNumber - 1].isAvailable = 1;
        strcpy(hotelRooms[roomNumber - 1].guestName, "");
        printf("Reservation for room %d has been canceled.\n", roomNumber);
    } else {
        printf("Room %d is not booked.\n", roomNumber);
    }
}

void showMenu() {
    printf("\n--- Hotel Management System Menu ---\n");
    printf("1. Display Rooms\n");
    printf("2. Book Room\n");
    printf("3. Check Room Availability\n");
    printf("4. Cancel Reservation\n");
    printf("5. Exit\n");
    printf("------------------------------------\n");
}

int main() {
    int choice;
    char guestName[50];
    int roomNumber;

    initializeRooms();
    
    while(1) {
        showMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                printf("Enter the room number to book: ");
                scanf("%d", &roomNumber);
                printf("Enter your name: ");
                scanf("%s", guestName);
                bookRoom(roomNumber, guestName);
                break;
            case 3:
                checkAvailability();
                break;
            case 4:
                printf("Enter the room number to cancel: ");
                scanf("%d", &roomNumber);
                cancelReservation(roomNumber);
                break;
            case 5:
                printf("Exiting the system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}