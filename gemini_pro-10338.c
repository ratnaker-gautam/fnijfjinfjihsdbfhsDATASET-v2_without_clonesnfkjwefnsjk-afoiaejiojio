//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 1000

// Define the room types
typedef enum {
    STANDARD,
    DELUXE,
    SUITE
} room_type;

// Define the guest status
typedef enum {
    CHECKED_IN,
    CHECKED_OUT
} guest_status;

// Define the room structure
typedef struct {
    int room_number;
    room_type type;
    float price;
    int availability;
} room;

// Define the guest structure
typedef struct {
    int guest_id;
    char *first_name;
    char *last_name;
    char *email;
    char *phone_number;
    guest_status status;
    room *current_room;
} guest;

// Define the hotel structure
typedef struct {
    char *name;
    room rooms[MAX_ROOMS];
    guest guests[MAX_GUESTS];
    int num_rooms;
    int num_guests;
} hotel;

// Create a new hotel
hotel *create_hotel(char *name) {
    hotel *new_hotel = malloc(sizeof(hotel));
    new_hotel->name = name;
    new_hotel->num_rooms = 0;
    new_hotel->num_guests = 0;

    return new_hotel;
}

// Add a new room to the hotel
void add_room(hotel *hotel, room_type type, float price) {
    hotel->rooms[hotel->num_rooms].room_number = hotel->num_rooms + 1;
    hotel->rooms[hotel->num_rooms].type = type;
    hotel->rooms[hotel->num_rooms].price = price;
    hotel->rooms[hotel->num_rooms].availability = 1;

    hotel->num_rooms++;
}

// Add a new guest to the hotel
void add_guest(hotel *hotel, char *first_name, char *last_name, char *email, char *phone_number) {
    hotel->guests[hotel->num_guests].guest_id = hotel->num_guests + 1;
    hotel->guests[hotel->num_guests].first_name = first_name;
    hotel->guests[hotel->num_guests].last_name = last_name;
    hotel->guests[hotel->num_guests].email = email;
    hotel->guests[hotel->num_guests].phone_number = phone_number;
    hotel->guests[hotel->num_guests].status = CHECKED_OUT;
    hotel->guests[hotel->num_guests].current_room = NULL;

    hotel->num_guests++;
}

// Check in a guest
void check_in_guest(hotel *hotel, int guest_id, int room_number) {
    // Find the guest by ID
    guest *guest = &hotel->guests[guest_id - 1];

    // Find the room by number
    room *room = &hotel->rooms[room_number - 1];

    // Check if the room is available
    if (room->availability == 0) {
        printf("Sorry, the room is not available.\n");
        return;
    }

    // Check in the guest
    guest->status = CHECKED_IN;
    guest->current_room = room;

    // Update the room availability
    room->availability = 0;

    printf("Guest %s %s checked in to room %d.\n", guest->first_name, guest->last_name, room->room_number);
}

// Check out a guest
void check_out_guest(hotel *hotel, int guest_id) {
    // Find the guest by ID
    guest *guest = &hotel->guests[guest_id - 1];

    // Check if the guest is checked in
    if (guest->status == CHECKED_OUT) {
        printf("Sorry, the guest is not checked in.\n");
        return;
    }

    // Check out the guest
    guest->status = CHECKED_OUT;
    guest->current_room->availability = 1;

    printf("Guest %s %s checked out of room %d.\n", guest->first_name, guest->last_name, guest->current_room->room_number);
}

// Print the hotel information
void print_hotel_info(hotel *hotel) {
    printf("Hotel Name: %s\n", hotel->name);
    printf("Number of Rooms: %d\n", hotel->num_rooms);
    printf("Number of Guests: %d\n", hotel->num_guests);

    for (int i = 0; i < hotel->num_rooms; i++) {
        printf("Room %d: ", hotel->rooms[i].room_number);

        switch (hotel->rooms[i].type) {
            case STANDARD:
                printf("Standard");
                break;
            case DELUXE:
                printf("Deluxe");
                break;
            case SUITE:
                printf("Suite");
                break;
        }

        printf(", $%.2f per night\n", hotel->rooms[i].price);
    }

    for (int i = 0; i < hotel->num_guests; i++) {
        printf("Guest %d: %s %s\n", hotel->guests[i].guest_id, hotel->guests[i].first_name, hotel->guests[i].last_name);

        if (hotel->guests[i].status == CHECKED_IN) {
            printf("Checked in to room %d\n", hotel->guests[i].current_room->room_number);
        } else {
            printf("Checked out\n");
        }
    }
}

// Free the memory allocated for the hotel
void destroy_hotel(hotel *hotel) {
    free(hotel);
}

// Main function
int main() {
    // Create a new hotel
    hotel *hotel = create_hotel("Grand Hotel");

    // Add some rooms to the hotel
    add_room(hotel, STANDARD, 100.00);
    add_room(hotel, DELUXE, 150.00);
    add_room(hotel, SUITE, 200.00);

    // Add some guests to the hotel
    add_guest(hotel, "John", "Doe", "john.doe@example.com", "555-123-4567");
    add_guest(hotel, "Jane", "Doe", "jane.doe@example.com", "555-123-4568");
    add_guest(hotel, "Bob", "Smith", "bob.smith@example.com", "555-123-4569");

    // Check in some guests
    check_in_guest(hotel, 1, 1);
    check_in_guest(hotel, 2, 2);

    // Check out some guests
    check_out_guest(hotel, 1);
    check_out_guest(hotel, 2);

    // Print the hotel information
    print_hotel_info(hotel);

    // Free the memory allocated for the hotel
    destroy_hotel(hotel);

    return 0;
}