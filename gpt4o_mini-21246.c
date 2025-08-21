//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50
#define ADDRESS_LENGTH 100

typedef struct {
    int roomNumber;
    char customerName[NAME_LENGTH];
    char customerAddress[ADDRESS_LENGTH];
    int isAvailable; // 1 = Available, 0 = Booked
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isAvailable = 1; // All rooms are initially available
    }
}

void displayRooms() {
    printf("\nRoom Number\tStatus\n");
    printf("-----------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\n", hotel[i].roomNumber,
               hotel[i].isAvailable ? "Available" : "Booked");
    }
}

void bookRoom() {
    int roomNumber;
    char name[NAME_LENGTH], address[ADDRESS_LENGTH];

    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !hotel[roomNumber - 1].isAvailable) {
        printf("Room is either invalid or already booked.\n");
        return;
    }

    printf("Enter customer name: ");
    getchar(); // to consume the newline character
    fgets(name, NAME_LENGTH, stdin);
    strtok(name, "\n"); // remove newline

    printf("Enter customer address: ");
    fgets(address, ADDRESS_LENGTH, stdin);
    strtok(address, "\n"); // remove newline

    hotel[roomNumber - 1].isAvailable = 0; // Mark room as booked
    strcpy(hotel[roomNumber - 1].customerName, name);
    strcpy(hotel[roomNumber - 1].customerAddress, address);
    printf("Room %d has been booked successfully.\n", roomNumber);
}

void checkOut() {
    int roomNumber;

    printf("Enter room number to check out: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS || hotel[roomNumber - 1].isAvailable) {
        printf("Invalid room number or the room is already available.\n");
        return;
    }

    hotel[roomNumber - 1].isAvailable = 1; // Mark room as available
    printf("Room %d has been checked out successfully.\n", roomNumber);
}

void viewCustomerDetails() {
    int roomNumber;

    printf("Enter room number to view customer details: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS || hotel[roomNumber - 1].isAvailable) {
        printf("Invalid room number or the room is not booked.\n");
        return;
    }

    printf("Customer Name: %s\n", hotel[roomNumber - 1].customerName);
    printf("Customer Address: %s\n", hotel[roomNumber - 1].customerAddress);
}

int main() {
    int choice;

    initializeRooms();

    do {
        printf("\nHotel Management System\n");
        printf("1. Display Rooms\n");
        printf("2. Book Room\n");
        printf("3. Check Out\n");
        printf("4. View Customer Details\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                checkOut();
                break;
            case 4:
                viewCustomerDetails();
                break;
            case 5:
                printf("Exiting the system.\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}