//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a struct to represent a hotel room
struct Room {
    char name[50];
    int price;
};

// Define a function to display room information
void displayRoomInfo(struct Room *room) {
    printf("Room Name: %s\n", room->name);
    printf("Price: %d\n", room->price);
}

// Define a function to book a room
void bookRoom(struct Room *room) {
    printf("Room booked!\n");
}

// Define a function to check room availability
int isRoomAvailable(struct Room *room) {
    return (room->price > 0);
}

// Define a function to handle hotel management tasks
void hotelManagement() {
    // Define an array of room objects
    struct Room rooms[] = {
        {"Single Room", 100},
        {"Double Room", 200},
        {"Suite", 500}
    };

    // Loop through the array of room objects
    for (int i = 0; i < sizeof(rooms) / sizeof(struct Room); i++) {
        // Display room information
        printf("Room %d: %s, Price: %d\n", i+1, rooms[i].name, rooms[i].price);

        // Check if room is available
        if (isRoomAvailable(&rooms[i])) {
            // Book room
            bookRoom(&rooms[i]);
            printf("Room %d booked!\n", i+1);
        }
    }
}

int main() {
    // Call the hotel management function
    hotelManagement();

    return 0;
}