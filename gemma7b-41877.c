//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Hotel Management System structure
typedef struct HotelManagementSystem {
    char name[20];
    int room_number;
    char room_type[20];
    int available;
    float price;
} HotelManagementSystem;

// Create an array of Hotel Management System structures
HotelManagementSystem hotel_management_system[100];

// Function to search for a room
int search_room(char *room_type, int budget) {
    int i = 0;
    for (i = 0; i < 100; i++) {
        if (strcmp(hotel_management_system[i].room_type, room_type) == 0 && hotel_management_system[i].available && hotel_management_system[i].price <= budget) {
            return i;
        }
    }
    return -1;
}

// Function to book a room
int book_room(char *name, int room_number, char *room_type, int available, float price) {
    int i = search_room(room_type, price);
    if (i != -1) {
        hotel_management_system[i].available = 0;
        strcpy(hotel_management_system[i].name, name);
        hotel_management_system[i].room_number = room_number;
        return 0;
    } else {
        return -1;
    }
}

int main() {
    book_room("John Doe", 101, "Suite", 1, 200.0);
    book_room("Jane Doe", 102, "Deluxe", 0, 150.0);
    book_room("Peter Pan", 103, "Standard", 1, 100.0);

    int room_number = search_room("Suite", 200.0);
    if (room_number != -1) {
        printf("Name: %s\n", hotel_management_system[room_number].name);
        printf("Room Number: %d\n", hotel_management_system[room_number].room_number);
        printf("Room Type: %s\n", hotel_management_system[room_number].room_type);
        printf("Available: %d\n", hotel_management_system[room_number].available);
        printf("Price: %.2f\n", hotel_management_system[room_number].price);
    } else {
        printf("No room found.\n");
    }

    return 0;
}