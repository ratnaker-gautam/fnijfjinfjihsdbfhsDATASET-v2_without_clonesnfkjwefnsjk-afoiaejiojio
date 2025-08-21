//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50

typedef struct {
    int roomNumber;
    char customerName[MAX_NAME_LEN];
    int nightsStayed;
    int isOccupied;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms();
void displayRooms();
void checkIn();
void checkOut();
void viewOccupancy();

int main() {
    int choice;

    initializeRooms();

    do {
        printf("Welcome to the Hotel Management System!\n");
        printf("1. Display Rooms\n");
        printf("2. Check-In\n");
        printf("3. Check-Out\n");
        printf("4. View Occupancy\n");
        printf("5. Exit\n");
        printf("Please enter your choice: ");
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
                viewOccupancy();
                break;
            case 5:
                printf("Thank you for using the Hotel Management System!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
        printf("\n");
    } while (choice != 5);

    return 0;
}

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0;
        hotel[i].nightsStayed = 0;
        strcpy(hotel[i].customerName, "None");
    }
}

void displayRooms() {
    printf("Room Number\tCustomer Name\tNights Stayed\tOccupied\n");
    printf("-------------------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t\t%d\t\t%s\n", hotel[i].roomNumber,
            hotel[i].isOccupied ? hotel[i].customerName : "Vacant",
            hotel[i].nightsStayed,
            hotel[i].isOccupied ? "Yes" : "No");
    }
}

void checkIn() {
    int roomNumber;
    char name[MAX_NAME_LEN];

    printf("Enter room number (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS || hotel[roomNumber - 1].isOccupied) {
        printf("Invalid room number or room already occupied!\n");
        return;
    }

    printf("Enter customer name: ");
    scanf(" %[^\n]%*c", name); // Read string with spaces
    hotel[roomNumber - 1].isOccupied = 1;
    strcpy(hotel[roomNumber - 1].customerName, name);
    printf("How many nights will the customer stay? ");
    scanf("%d", &hotel[roomNumber - 1].nightsStayed);

    printf("Check-in successful for room number %d.\n", roomNumber);
}

void checkOut() {
    int roomNumber;

    printf("Enter room number to check out (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !hotel[roomNumber - 1].isOccupied) {
        printf("Invalid room number or room is not occupied!\n");
        return;
    }

    printf("Checking out %s from room number %d.\n", hotel[roomNumber - 1].customerName, roomNumber);
    hotel[roomNumber - 1].isOccupied = 0;
    hotel[roomNumber - 1].nightsStayed = 0;
    strcpy(hotel[roomNumber - 1].customerName, "None");
}

void viewOccupancy() {
    int occupiedRooms = 0;

    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isOccupied) {
            occupiedRooms++;
        }
    }
    printf("Total rooms occupied: %d out of %d\n", occupiedRooms, MAX_ROOMS);
}