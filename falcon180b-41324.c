//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100
#define MAX_ROOM_TYPES 10

typedef struct {
    int roomNumber;
    char roomType[20];
    int isAvailable;
    int guestId;
} Room;

typedef struct {
    char name[50];
    int age;
    char gender[10];
    int roomNumber;
} Guest;

Room rooms[MAX_ROOMS];
Guest guests[MAX_GUESTS];

int numRooms = 0, numGuests = 0;

void createRoom(int roomNumber, char roomType[], int isAvailable) {
    strcpy(rooms[numRooms].roomType, roomType);
    rooms[numRooms].roomNumber = roomNumber;
    rooms[numRooms].isAvailable = isAvailable;
    numRooms++;
}

void createGuest(char name[], int age, char gender[], int roomNumber) {
    strcpy(guests[numGuests].name, name);
    guests[numGuests].age = age;
    strcpy(guests[numGuests].gender, gender);
    guests[numGuests].roomNumber = roomNumber;
    numGuests++;
}

void displayRooms() {
    printf("Room Number\tRoom Type\tIs Available?\n");
    for (int i = 0; i < numRooms; i++) {
        printf("%d\t\t%s\t\t%d\n", rooms[i].roomNumber, rooms[i].roomType, rooms[i].isAvailable);
    }
}

void displayGuests() {
    printf("Name\t\tAge\t\tGender\t\tRoom Number\n");
    for (int i = 0; i < numGuests; i++) {
        printf("%s\t\t%d\t\t%s\t\t%d\n", guests[i].name, guests[i].age, guests[i].gender, guests[i].roomNumber);
    }
}

int main() {
    createRoom(101, "Single", 1);
    createRoom(102, "Double", 1);
    createRoom(103, "Triple", 1);

    createGuest("John Doe", 30, "Male", 101);
    createGuest("Jane Doe", 28, "Female", 102);

    displayRooms();
    displayGuests();

    return 0;
}