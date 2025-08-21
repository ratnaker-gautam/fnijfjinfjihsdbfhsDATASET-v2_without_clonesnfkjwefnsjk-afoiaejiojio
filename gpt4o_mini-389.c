//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define ROOM_TYPE_LEN 30
#define CUSTOMER_NAME_LEN 50

typedef struct {
    int roomNumber;
    char roomType[ROOM_TYPE_LEN];
    int isAvailable;
    float price;
    char customerName[CUSTOMER_NAME_LEN];
} Room;

Room hotel[MAX_ROOMS];
int roomCount = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1; // Room numbers start from 1
        hotel[i].isAvailable = 1; // All rooms are available initially
        snprintf(hotel[i].roomType, ROOM_TYPE_LEN, "Standard"); // Default room type
        hotel[i].price = 100.0; // Default price
        strcpy(hotel[i].customerName, ""); // No customer assigned
    }
    roomCount = MAX_ROOMS;
}

void addRoom(int roomNumber, const char* roomType, float price) {
    if (roomNumber > 0 && roomNumber <= MAX_ROOMS) {
        hotel[roomNumber - 1].isAvailable = 1;
        snprintf(hotel[roomNumber - 1].roomType, ROOM_TYPE_LEN, "%s", roomType);
        hotel[roomNumber - 1].price = price;
        printf("Room %d added successfully.\n", roomNumber);
    } else {
        printf("Invalid room number!\n");
    }
}

void deleteRoom(int roomNumber) {
    if (roomNumber > 0 && roomNumber <= MAX_ROOMS) {
        hotel[roomNumber - 1].isAvailable = 1;
        strcpy(hotel[roomNumber - 1].roomType, ""); 
        hotel[roomNumber - 1].price = 0; 
        strcpy(hotel[roomNumber - 1].customerName, "");
        printf("Room %d deleted successfully.\n", roomNumber);
    } else {
        printf("Invalid room number!\n");
    }
}

void bookRoom(int roomNumber, const char* customerName) {
    if (roomNumber > 0 && roomNumber <= MAX_ROOMS) {
        if (hotel[roomNumber - 1].isAvailable) {
            hotel[roomNumber - 1].isAvailable = 0;
            strcpy(hotel[roomNumber - 1].customerName, customerName);
            printf("Room %d booked successfully for %s.\n", roomNumber, customerName);
        } else {
            printf("Room %d is not available.\n", roomNumber);
        }
    } else {
        printf("Invalid room number!\n");
    }
}

void checkOutRoom(int roomNumber) {
    if (roomNumber > 0 && roomNumber <= MAX_ROOMS) {
        if (!hotel[roomNumber - 1].isAvailable) {
            hotel[roomNumber - 1].isAvailable = 1;
            strcpy(hotel[roomNumber - 1].customerName, "");
            printf("Checked out from room %d successfully.\n", roomNumber);
        } else {
            printf("Room %d is already available.\n", roomNumber);
        }
    } else {
        printf("Invalid room number!\n");
    }
}

void viewAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < roomCount; i++) {
        if (hotel[i].isAvailable) {
            printf("Room Number: %d, Type: %s, Price: %.2f\n",
                   hotel[i].roomNumber, hotel[i].roomType, hotel[i].price);
        }
    }
}

void searchRoom(int roomNumber) {
    if (roomNumber > 0 && roomNumber <= MAX_ROOMS) {
        if (hotel[roomNumber - 1].isAvailable) {
            printf("Room %d is available.\n", roomNumber);
        } else {
            printf("Room %d is booked by %s.\n",
                   roomNumber, hotel[roomNumber - 1].customerName);
        }
    } else {
        printf("Invalid room number!\n");
    }
}

int main() {
    int choice, roomNumber;
    char customerName[CUSTOMER_NAME_LEN];
    char roomType[ROOM_TYPE_LEN];
    float price;

    initializeRooms();

    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Add Room\n");
        printf("2. Delete Room\n");
        printf("3. Book Room\n");
        printf("4. Check-Out Room\n");
        printf("5. View Available Rooms\n");
        printf("6. Search Room\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Room Number: ");
                scanf("%d", &roomNumber);
                printf("Enter Room Type: ");
                scanf("%s", roomType);
                printf("Enter Room Price: ");
                scanf("%f", &price);
                addRoom(roomNumber, roomType, price);
                break;
            case 2:
                printf("Enter Room Number to delete: ");
                scanf("%d", &roomNumber);
                deleteRoom(roomNumber);
                break;
            case 3:
                printf("Enter Room Number to book: ");
                scanf("%d", &roomNumber);
                printf("Enter Customer Name: ");
                scanf("%s", customerName);
                bookRoom(roomNumber, customerName);
                break;
            case 4:
                printf("Enter Room Number to check out: ");
                scanf("%d", &roomNumber);
                checkOutRoom(roomNumber);
                break;
            case 5:
                viewAvailableRooms();
                break;
            case 6:
                printf("Enter Room Number to search: ");
                scanf("%d", &roomNumber);
                searchRoom(roomNumber);
                break;
            case 7:
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}