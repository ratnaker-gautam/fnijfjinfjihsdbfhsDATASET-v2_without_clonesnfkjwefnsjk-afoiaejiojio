//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: calm
#include <stdio.h>
#include <stdlib.h>

// Structure to hold room information
struct Room {
    int id;
    int price;
    int status; // 0: empty, 1: occupied
};

// Function to book a room
int bookRoom(struct Room* roomList, int roomNumber) {
    for (int i = 0; i < 10; i++) { // assuming 10 rooms
        if (roomList[i].status == 0) {
            printf("Room %d is available. Booking...\n", roomNumber);
            roomList[i].status = 1;
            return 1;
        }
    }
    printf("No room is available.\n");
    return 0;
}

// Function to check-out from a room
int checkOut(struct Room* roomList, int roomNumber) {
    for (int i = 0; i < 10; i++) { // assuming 10 rooms
        if (roomList[i].status == 1 && roomList[i].id == roomNumber) {
            printf("Checking out from Room %d\n", roomNumber);
            roomList[i].status = 0;
            return 1;
        }
    }
    printf("No such room is available.\n");
    return 0;
}

// Function to print room status
void printRoomStatus(struct Room* roomList) {
    for (int i = 0; i < 10; i++) {
        printf("Room %d: %s\n", i, roomList[i].status == 0? "empty" : "occupied");
    }
}

// Main function
int main() {
    struct Room roomList[10]; // Assuming 10 rooms

    // Initialize room status
    for (int i = 0; i < 10; i++) {
        roomList[i].status = 0;
    }

    printf("Welcome to the Hotel Management System!\n");

    // Book a room
    int roomNumber = 1;
    while (bookRoom(roomList, roomNumber)) {
        printf("Booking successful. Your room number is %d.\n", roomNumber);
        roomNumber++;
    }

    // Check out from room
    printf("Checking out...\n");
    checkOut(roomList, 1);

    // Print room status
    printf("Room Status:\n");
    printRoomStatus(roomList);

    return 0;
}