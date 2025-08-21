//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define ROOM_TYPE_LENGTH 30
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char type[ROOM_TYPE_LENGTH];
    float price;
    int isBooked;
    char guestName[NAME_LENGTH];
} Room;

void initializeRooms(Room rooms[], int size);
void displayAvailableRooms(Room rooms[], int size);
void bookRoom(Room rooms[], int size);
void checkOutRoom(Room rooms[], int size);
void saveRoomsToFile(Room rooms[], int size);
void loadRoomsFromFile(Room rooms[], int *size);

int main() {
    Room rooms[MAX_ROOMS];
    int roomCount = 0;
    int choice;

    loadRoomsFromFile(rooms, &roomCount);
    if(roomCount == 0) {
        initializeRooms(rooms, MAX_ROOMS);
        roomCount = MAX_ROOMS;
    }

    while (1) {
        printf("\n--- Hotel Management System ---\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Check Out Room\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayAvailableRooms(rooms, roomCount);
                break;
            case 2:
                bookRoom(rooms, roomCount);
                break;
            case 3:
                checkOutRoom(rooms, roomCount);
                break;
            case 4:
                saveRoomsToFile(rooms, roomCount);
                printf("Exiting the system.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void initializeRooms(Room rooms[], int size) {
    for (int i = 0; i < size; i++) {
        rooms[i].roomNumber = i + 1;
        snprintf(rooms[i].type, ROOM_TYPE_LENGTH, "Room Type %d", (i % 3) + 1);
        rooms[i].price = 100.00 + (i % 3) * 50; // Different pricing
        rooms[i].isBooked = 0;
        strcpy(rooms[i].guestName, "Not Booked");
    }
}

void displayAvailableRooms(Room rooms[], int size) {
    printf("\nAvailable Rooms:\n");
    int available = 0;
    for (int i = 0; i < size; i++) {
        if (!rooms[i].isBooked) {
            printf("Room Number: %d, Type: %s, Price: $%.2f\n", 
                   rooms[i].roomNumber, rooms[i].type, rooms[i].price);
            available++;
        }
    }
    if (available == 0)
        printf("No rooms available.\n");
}

void bookRoom(Room rooms[], int size) {
    int roomNumber;
    char guestName[NAME_LENGTH];
    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);
    if (roomNumber < 1 || roomNumber > size || rooms[roomNumber - 1].isBooked) {
        printf("Invalid or already booked room number.\n");
        return;
    }
    printf("Enter guest name: ");
    scanf(" %[^\n]%*c", guestName); // Read string with spaces
    rooms[roomNumber - 1].isBooked = 1;
    strcpy(rooms[roomNumber - 1].guestName, guestName);
    printf("Room %d booked successfully for %s.\n", roomNumber, guestName);
}

void checkOutRoom(Room rooms[], int size) {
    int roomNumber;
    printf("Enter room number to check out: ");
    scanf("%d", &roomNumber);
    if (roomNumber < 1 || roomNumber > size || !rooms[roomNumber - 1].isBooked) {
        printf("Invalid or not booked room number.\n");
        return;
    }
    rooms[roomNumber - 1].isBooked = 0;
    strcpy(rooms[roomNumber - 1].guestName, "Not Booked");
    printf("Checked out successfully from room %d.\n", roomNumber);
}

void saveRoomsToFile(Room rooms[], int size) {
    FILE *file = fopen("rooms.dat", "wb");
    if (!file) {
        printf("Failed to save room data.\n");
        return;
    }
    fwrite(rooms, sizeof(Room), size, file);
    fclose(file);
    printf("Room data saved successfully.\n");
}

void loadRoomsFromFile(Room rooms[], int *size) {
    FILE *file = fopen("rooms.dat", "rb");
    if (!file) {
        *size = 0;
        return; // File not found, initialize rooms later
    }
    *size = fread(rooms, sizeof(Room), MAX_ROOMS, file);
    fclose(file);
    printf("Room data loaded successfully.\n");
}