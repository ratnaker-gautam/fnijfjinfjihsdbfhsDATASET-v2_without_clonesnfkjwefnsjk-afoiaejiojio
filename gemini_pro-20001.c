//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Create a struct to store hotel information
typedef struct Hotel {
    char name[50];
    char address[100];
    int num_rooms;
    int num_occupied;
    float avg_price;
} Hotel;

// Create a function to display the hotel information
void display_hotel(Hotel hotel) {
    printf("Hotel Name: %s\n", hotel.name);
    printf("Hotel Address: %s\n", hotel.address);
    printf("Number of Rooms: %d\n", hotel.num_rooms);
    printf("Number of Occupied Rooms: %d\n", hotel.num_occupied);
    printf("Average Price: %.2f\n", hotel.avg_price);
}

// Create a function to add a new hotel
Hotel add_hotel(char *name, char *address, int num_rooms, float avg_price) {
    Hotel hotel;
    strcpy(hotel.name, name);
    strcpy(hotel.address, address);
    hotel.num_rooms = num_rooms;
    hotel.num_occupied = 0;
    hotel.avg_price = avg_price;
    return hotel;
}

// Create a function to book a room
void book_room(Hotel *hotel) {
    if (hotel->num_occupied < hotel->num_rooms) {
        hotel->num_occupied++;
        printf("Room booked successfully!\n");
    } else {
        printf("Sorry, the hotel is fully booked.\n");
    }
}

// Create a function to check out a room
void check_out_room(Hotel *hotel) {
    if (hotel->num_occupied > 0) {
        hotel->num_occupied--;
        printf("Room checked out successfully!\n");
    } else {
        printf("Sorry, there are no rooms to check out.\n");
    }
}

// Create a function to display all hotels
void display_all_hotels(Hotel *hotels, int num_hotels) {
    for (int i = 0; i < num_hotels; i++) {
        display_hotel(hotels[i]);
        printf("\n");
    }
}

int main() {
    // Create an array of hotels
    Hotel hotels[3];

    // Add hotels to the array
    hotels[0] = add_hotel("Hotel A", "123 Main Street", 100, 100.0);
    hotels[1] = add_hotel("Hotel B", "456 Oak Street", 200, 150.0);
    hotels[2] = add_hotel("Hotel C", "789 Pine Street", 300, 200.0);

    // Display all hotels
    printf("Welcome to the Hotel Management System!\n\n");
    display_all_hotels(hotels, 3);

    // Book a room in Hotel A
    book_room(&hotels[0]);

    // Check out a room in Hotel B
    check_out_room(&hotels[1]);

    // Display all hotels again
    printf("\nUpdated Hotel Information:\n\n");
    display_all_hotels(hotels, 3);

    return 0;
}