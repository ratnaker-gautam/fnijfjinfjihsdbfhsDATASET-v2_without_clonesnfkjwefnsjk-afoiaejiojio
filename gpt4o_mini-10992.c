//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50
#define ADDRESS_LENGTH 100

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isBooked; // 0 for available, 1 for booked
} Room;

typedef struct {
    char name[NAME_LENGTH];
    char address[ADDRESS_LENGTH];
    Room rooms[MAX_ROOMS];
    int totalRooms;
} Hotel;

// Function Prototypes
void initializeHotel(Hotel *hotel, const char *name, const char *address);
void displayRooms(const Hotel *hotel);
void bookRoom(Hotel *hotel, int roomNumber, const char *guestName);
void checkoutRoom(Hotel *hotel, int roomNumber);
void displayMenu();
int findRoomIndex(const Hotel *hotel, int roomNumber);

int main() {
    Hotel hotel;
    initializeHotel(&hotel, "Future Stay Hotel", "123 Future Ave, Metropolis");

    int choice, roomNumber;
    char guestName[NAME_LENGTH];

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms(&hotel);
                break;
            case 2:
                printf("Enter room number to book: ");
                scanf("%d", &roomNumber);
                printf("Enter guest name: ");
                scanf(" %[^\n]", guestName);
                bookRoom(&hotel, roomNumber, guestName);
                break;
            case 3:
                printf("Enter room number to checkout: ");
                scanf("%d", &roomNumber);
                checkoutRoom(&hotel, roomNumber);
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void initializeHotel(Hotel *hotel, const char *name, const char *address) {
    strcpy(hotel->name, name);
    strcpy(hotel->address, address);
    hotel->totalRooms = MAX_ROOMS;

    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel->rooms[i].roomNumber = i + 1;
        hotel->rooms[i].isBooked = 0;
        strcpy(hotel->rooms[i].guestName, "None");
    }
}

void displayRooms(const Hotel *hotel) {
    printf("Room Number\tGuest Name\tStatus\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < hotel->totalRooms; i++) {
        printf("%d\t\t%s\t\t%s\n",
               hotel->rooms[i].roomNumber,
               hotel->rooms[i].guestName,
               hotel->rooms[i].isBooked ? "Booked" : "Available");
    }
}

void bookRoom(Hotel *hotel, int roomNumber, const char *guestName) {
    int index = findRoomIndex(hotel, roomNumber);
    if (index == -1) {
        printf("Room %d does not exist!\n", roomNumber);
        return;
    }
    
    if (hotel->rooms[index].isBooked) {
        printf("Room %d is already booked!\n", roomNumber);
    } else {
        hotel->rooms[index].isBooked = 1;
        strcpy(hotel->rooms[index].guestName, guestName);
        printf("Room %d successfully booked for %s.\n", roomNumber, guestName);
    }
}

void checkoutRoom(Hotel *hotel, int roomNumber) {
    int index = findRoomIndex(hotel, roomNumber);
    if (index == -1) {
        printf("Room %d does not exist!\n", roomNumber);
        return;
    }

    if (!hotel->rooms[index].isBooked) {
        printf("Room %d is already available!\n", roomNumber);
    } else {
        hotel->rooms[index].isBooked = 0;
        strcpy(hotel->rooms[index].guestName, "None");
        printf("Room %d has been checked out.\n", roomNumber);
    }
}

void displayMenu() {
    printf("\n--- Hotel Management System ---\n");
    printf("1. Display Rooms\n");
    printf("2. Book a Room\n");
    printf("3. Checkout a Room\n");
    printf("4. Exit\n");
}

int findRoomIndex(const Hotel *hotel, int roomNumber) {
    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        return -1;
    }
    return roomNumber - 1;
}