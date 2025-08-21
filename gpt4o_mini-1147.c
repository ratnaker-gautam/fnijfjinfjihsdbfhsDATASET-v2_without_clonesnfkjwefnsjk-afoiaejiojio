//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char type[20];
    int isOccupied;
    char guestName[MAX_NAME_LENGTH];
} Room;

Room rooms[MAX_ROOMS];
int roomCount = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        strcpy(rooms[i].type, "Standard");
        rooms[i].isOccupied = 0;
    }
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < roomCount; i++) {
        if (!rooms[i].isOccupied) {
            printf("Room Number: %d, Type: %s\n", rooms[i].roomNumber, rooms[i].type);
        }
    }
}

void createReservation() {
    char name[MAX_NAME_LENGTH];
    int roomNumber;
    
    printf("Enter guest name: ");
    scanf("%s", name);
    
    printf("Enter room number: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber <= 0 || roomNumber > roomCount || rooms[roomNumber - 1].isOccupied) {
        printf("Invalid Room Number or Room is already booked!\n");
        return;
    }
    
    rooms[roomNumber - 1].isOccupied = 1;
    strcpy(rooms[roomNumber - 1].guestName, name);
    
    printf("Reservation successful! Guest Name: %s, Room Number: %d\n", name, roomNumber);
}

void checkOut() {
    int roomNumber;
    
    printf("Enter room number to check out: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber <= 0 || roomNumber > roomCount || !rooms[roomNumber - 1].isOccupied) {
        printf("Invalid Room Number or Room is not occupied!\n");
        return;
    }

    rooms[roomNumber - 1].isOccupied = 0;
    strcpy(rooms[roomNumber - 1].guestName, "");
    
    printf("Check-out successful for Room Number: %d\n", roomNumber);
}

void viewGuestDetails() {
    int roomNumber;
    
    printf("Enter room number to view guest details: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber <= 0 || roomNumber > roomCount) {
        printf("Invalid Room Number!\n");
        return;
    }

    if (rooms[roomNumber - 1].isOccupied) {
        printf("Room Number: %d, Guest Name: %s, Room Type: %s\n", 
               rooms[roomNumber - 1].roomNumber, 
               rooms[roomNumber - 1].guestName, 
               rooms[roomNumber - 1].type);
    } else {
        printf("Room Number: %d is not occupied.\n", roomNumber);
    }
}

void displayMenu() {
    printf("\n--- Futuristic Hotel Management System ---\n");
    printf("1. Create Reservation\n");
    printf("2. Check Out\n");
    printf("3. View Guest Details\n");
    printf("4. Display Available Rooms\n");
    printf("5. Exit\n");
    printf("------------------------------------------\n");
    printf("Select an option: ");
}

int main() {
    int choice;
    
    roomCount = MAX_ROOMS; // Let's consider all rooms available for now
    initializeRooms();
    
    do {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createReservation();
                break;
            case 2:
                checkOut();
                break;
            case 3:
                viewGuestDetails();
                break;
            case 4:
                displayAvailableRooms();
                break;
            case 5:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 5);

    return 0;
}