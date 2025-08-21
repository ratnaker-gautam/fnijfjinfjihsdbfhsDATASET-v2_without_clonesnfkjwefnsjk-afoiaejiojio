//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isOccupied;
} Room;

Room hotel[MAX_ROOMS];

void initializeHotel() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0;
        strcpy(hotel[i].guestName, "");
    }
}

void displayRooms() {
    printf("Room Number\tGuest Name\tStatus\n");
    printf("----------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t\t%s\n", 
            hotel[i].roomNumber, 
            hotel[i].isOccupied ? hotel[i].guestName : "Available", 
            hotel[i].isOccupied ? "Occupied" : "Available");
    }
}

void checkIn() {
    int roomNum;
    char guest[NAME_LENGTH];

    printf("Enter room number (1-%d) for check-in: ", MAX_ROOMS);
    scanf("%d", &roomNum);

    if (roomNum < 1 || roomNum > MAX_ROOMS || hotel[roomNum-1].isOccupied) {
        printf("Invalid room number or already occupied!\n");
        return;
    }

    printf("Enter guest name: ");
    getchar();  // consume newline
    fgets(guest, NAME_LENGTH, stdin);
    guest[strcspn(guest, "\n")] = 0;  // remove newline char
    
    hotel[roomNum - 1].isOccupied = 1;
    strcpy(hotel[roomNum - 1].guestName, guest);

    printf("Checked in %s to room %d.\n", guest, roomNum);
}

void checkOut() {
    int roomNum;

    printf("Enter room number (1-%d) for check-out: ", MAX_ROOMS);
    scanf("%d", &roomNum);

    if (roomNum < 1 || roomNum > MAX_ROOMS || !hotel[roomNum-1].isOccupied) {
        printf("Invalid room number or not occupied!\n");
        return;
    }

    printf("Checked out %s from room %d.\n", hotel[roomNum - 1].guestName, roomNum);
    hotel[roomNum - 1].isOccupied = 0;
    strcpy(hotel[roomNum - 1].guestName, "");  // Clear guest name
}

void searchGuest() {
    char guest[NAME_LENGTH];
    printf("Enter guest name to search: ");
    getchar();  // consume newline
    fgets(guest, NAME_LENGTH, stdin);
    guest[strcspn(guest, "\n")] = 0;  // remove newline char

    int found = 0;
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isOccupied && strcmp(hotel[i].guestName, guest) == 0) {
            printf("Guest %s found in room %d.\n", guest, hotel[i].roomNumber);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Guest %s not found in any room.\n", guest);
    }
}

void displayMenu() {
    printf("\nHotel Management System\n");
    printf("1. Check In\n");
    printf("2. Check Out\n");
    printf("3. Display Rooms\n");
    printf("4. Search Guest\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    initializeHotel();
    int choice;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                checkIn();
                break;
            case 2:
                checkOut();
                break;
            case 3:
                displayRooms();
                break;
            case 4:
                searchGuest();
                break;
            case 5:
                printf("Exiting the Hotel Management System.\n");
                exit(0);
            default:
                printf("Invalid option! Please choose again.\n");
        }
    }

    return 0;
}