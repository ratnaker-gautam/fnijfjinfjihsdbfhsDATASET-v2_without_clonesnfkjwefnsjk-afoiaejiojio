//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ROOMS 50
#define MAX_NAME_LENGTH 100

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];
    int isOccupied;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0; // 0 means empty, 1 means occupied
        strcpy(hotel[i].guestName, ""); // No guest yet
    }
}

void displayRooms() {
    printf("\nRoom Status:\n");
    printf("Room No\tGuest Name\tStatus\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t%s\t\t%s\n", hotel[i].roomNumber, hotel[i].guestName, 
               hotel[i].isOccupied ? "Occupied" : "Available");
    }
    printf("\n");
}

void checkIn() {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];

    printf("\nEnter Room Number (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel[roomNumber - 1].isOccupied) {
        printf("Room already occupied!\n");
        return;
    }

    printf("Enter Guest Name: ");
    getchar(); // To consume newline from previous input
    fgets(guestName, MAX_NAME_LENGTH, stdin);
    guestName[strcspn(guestName, "\n")] = 0; // To remove the newline at the end

    hotel[roomNumber - 1].isOccupied = 1;
    strcpy(hotel[roomNumber - 1].guestName, guestName);
    printf("Check-in successful for %s in room %d.\n", guestName, roomNumber);
}

void checkOut() {
    int roomNumber;

    printf("\nEnter Room Number to Check Out (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotel[roomNumber - 1].isOccupied) {
        printf("Room is already empty!\n");
        return;
    }

    printf("Checked out %s from room %d.\n", hotel[roomNumber - 1].guestName, roomNumber);
    hotel[roomNumber - 1].isOccupied = 0;
    strcpy(hotel[roomNumber - 1].guestName, "");
}

void mainMenu() {
    int choice;

    do {
        printf("\nWelcome to the Retro Hotel Management System!\n");
        printf("1. Display Rooms\n");
        printf("2. Check In\n");
        printf("3. Check Out\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                checkIn();
                break;
            case 3:
                checkOut();
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);
}

int main() {
    initializeRooms();
    mainMenu();
    return 0;
}