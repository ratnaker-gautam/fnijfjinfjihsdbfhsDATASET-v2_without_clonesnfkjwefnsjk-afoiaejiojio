//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOM 100
#define NAME_LEN 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LEN];
    int isOccupied;
} Room;

Room hotel[MAX_ROOM];

// Function prototypes
void initializeRooms();
void displayMenu();
void bookRoom();
void checkOut();
void viewRooms();
void viewAvailableRooms();

int main() {
    int choice;
    initializeRooms();

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: bookRoom(); break; 
            case 2: checkOut(); break;
            case 3: viewRooms(); break;
            case 4: viewAvailableRooms(); break;
            case 5: exit(0); break;
            default: printf("Invalid choice, please try again.\n");
        }
    }
    return 0;
}

void initializeRooms() {
    for (int i = 0; i < MAX_ROOM; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0;
    }
    printf("Hotel management system initialized.\n");
}

void displayMenu() {
    printf("\n--- Hotel Management System ---\n");
    printf("1. Book Room\n");
    printf("2. Check Out\n");
    printf("3. View All Rooms\n");
    printf("4. View Available Rooms\n");
    printf("5. Exit\n");
}

void bookRoom() {
    int roomNumber;
    char guestName[NAME_LEN];
    
    printf("Enter room number to book (1-%d): ", MAX_ROOM);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOM) {
        printf("Invalid room number.\n");
        return;
    }

    if (hotel[roomNumber - 1].isOccupied) {
        printf("Room %d is already occupied.\n", roomNumber);
        return;
    }

    printf("Enter guest name: ");
    getchar(); // flush newline
    fgets(guestName, NAME_LEN, stdin);
    guestName[strcspn(guestName, "\n")] = 0; // Remove trailing newline

    hotel[roomNumber - 1].isOccupied = 1;
    strcpy(hotel[roomNumber - 1].guestName, guestName);
    printf("Room %d booked successfully for %s.\n", roomNumber, guestName);
}

void checkOut() {
    int roomNumber;
    
    printf("Enter room number to check out (1-%d): ", MAX_ROOM);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOM) {
        printf("Invalid room number.\n");
        return;
    }

    if (!hotel[roomNumber - 1].isOccupied) {
        printf("Room %d is already vacant.\n", roomNumber);
        return;
    }

    hotel[roomNumber - 1].isOccupied = 0;
    memset(hotel[roomNumber - 1].guestName, 0, NAME_LEN);
    printf("Checked out from room %d successfully.\n", roomNumber);
}

void viewRooms() {
    printf("\n--- Room Status ---\n");
    for (int i = 0; i < MAX_ROOM; i++) {
        printf("Room %d: %s\n", hotel[i].roomNumber, hotel[i].isOccupied ? hotel[i].guestName : "Vacant");
    }
}

void viewAvailableRooms() {
    printf("\n--- Available Rooms ---\n");
    for (int i = 0; i < MAX_ROOM; i++) {
        if (!hotel[i].isOccupied) {
            printf("Room %d is available.\n", hotel[i].roomNumber);
        }
    }
}