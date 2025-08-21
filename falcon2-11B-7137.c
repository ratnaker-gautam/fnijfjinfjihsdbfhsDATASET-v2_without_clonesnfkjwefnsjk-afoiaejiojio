//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: beginner-friendly
#include <stdio.h>

// Define a struct for a hotel room
typedef struct hotel_room {
    char name[100];
    int price;
} HotelRoom;

// Define a function to print out information about a hotel room
void print_room_info(HotelRoom room) {
    printf("Room: %s\n", room.name);
    printf("Price: %d\n", room.price);
}

// Define a function to add a new hotel room to the hotel management system
void add_room(HotelRoom room) {
    // Add room to the hotel management system
    printf("Adding room: %s at $%d\n", room.name, room.price);
}

// Define a function to remove a hotel room from the hotel management system
void remove_room(HotelRoom room) {
    // Remove room from the hotel management system
    printf("Removing room: %s at $%d\n", room.name, room.price);
}

// Define a function to update the price of a hotel room
void update_price(HotelRoom room) {
    // Update the price of the room in the hotel management system
    printf("Updating price of room: %s at $%d\n", room.name, room.price);
}

int main() {
    // Create a new hotel room
    HotelRoom room1;
    strcpy(room1.name, "Standard Room");
    room1.price = 100;

    // Add the room to the hotel management system
    add_room(room1);

    // Print out information about the room
    print_room_info(room1);

    // Update the price of the room
    update_price(room1);

    // Remove the room from the hotel management system
    remove_room(room1);

    return 0;
}