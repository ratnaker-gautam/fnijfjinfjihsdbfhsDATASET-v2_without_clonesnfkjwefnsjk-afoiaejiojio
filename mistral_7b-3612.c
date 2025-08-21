//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_NAME_LEN 50
#define MAX_PHONE_LEN 15

typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
    int roomNumber;
    int isOccupied;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        strcpy(rooms[i].name, "");
        strcpy(rooms[i].phone, "");
        rooms[i].roomNumber = i + 1;
        rooms[i].isOccupied = 0;
    }
}

void printAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].isOccupied) {
            printf("Room %d: vacant\n", rooms[i].roomNumber);
        }
    }
}

void bookRoom(int roomNumber, const char* name, const char* phone) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].roomNumber == roomNumber && !rooms[i].isOccupied) {
            strcpy(rooms[i].name, name);
            strcpy(rooms[i].phone, phone);
            rooms[i].isOccupied = 1;
            printf("Room %d booked successfully for %s (%s).\n", roomNumber, name, phone);
            return;
        }
    }
    printf("Room %d not found or already occupied.\n", roomNumber);
}

int main() {
    initializeRooms();
    printAvailableRooms();
    bookRoom(3, "John Doe", "555-1234");
    printAvailableRooms();
    return 0;
}