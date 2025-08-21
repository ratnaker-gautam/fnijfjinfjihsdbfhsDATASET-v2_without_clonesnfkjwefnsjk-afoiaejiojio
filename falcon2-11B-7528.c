//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Global Variables
int numRooms;
int numRoomsAvailable;
int currentRoom;
char room[100];
int currentCost;
int currentCapacity;

void initializeSystem(int numRooms, int numRoomsAvailable) {
    numRooms = numRooms;
    numRoomsAvailable = numRoomsAvailable;
}

void displaySystem() {
    printf("Total Rooms: %d\n", numRooms);
    printf("Available Rooms: %d\n", numRoomsAvailable);
    printf("Current Room: %d\n", currentRoom);
    printf("Room: %s\n", room);
    printf("Current Cost: %d\n", currentCost);
    printf("Current Capacity: %d\n", currentCapacity);
}

void changeRoom(int newRoom) {
    currentRoom = newRoom;
    room[0] = '\0';
    printf("Changed room to: %d\n", newRoom);
}

void increaseCapacity(int newCapacity) {
    currentCapacity = newCapacity;
    printf("Increased capacity to: %d\n", newCapacity);
}

int main() {
    int numRooms = 10;
    int numRoomsAvailable = 5;

    initializeSystem(numRooms, numRoomsAvailable);

    printf("Current System Information:\n");
    displaySystem();

    changeRoom(3);
    displaySystem();

    increaseCapacity(10);
    displaySystem();

    return 0;
}