//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct room {
    int room_number;
    char *room_type;
    double room_price;
    int room_availability;
} room;

typedef struct hotel {
    char *hotel_name;
    char *hotel_address;
    char *hotel_phone;
    room *rooms;
    int num_rooms;
} hotel;

hotel *create_hotel(char *hotel_name, char *hotel_address, char *hotel_phone, int num_rooms) {
    hotel *new_hotel = malloc(sizeof(hotel));
    new_hotel->hotel_name = malloc(strlen(hotel_name) + 1);
    strcpy(new_hotel->hotel_name, hotel_name);
    new_hotel->hotel_address = malloc(strlen(hotel_address) + 1);
    strcpy(new_hotel->hotel_address, hotel_address);
    new_hotel->hotel_phone = malloc(strlen(hotel_phone) + 1);
    strcpy(new_hotel->hotel_phone, hotel_phone);
    new_hotel->rooms = malloc(num_rooms * sizeof(room));
    new_hotel->num_rooms = num_rooms;
    return new_hotel;
}

void destroy_hotel(hotel *hotel) {
    free(hotel->hotel_name);
    free(hotel->hotel_address);
    free(hotel->hotel_phone);
    for (int i = 0; i < hotel->num_rooms; i++) {
        free(hotel->rooms[i].room_type);
    }
    free(hotel->rooms);
    free(hotel);
}

room *create_room(int room_number, char *room_type, double room_price, int room_availability) {
    room *new_room = malloc(sizeof(room));
    new_room->room_number = room_number;
    new_room->room_type = malloc(strlen(room_type) + 1);
    strcpy(new_room->room_type, room_type);
    new_room->room_price = room_price;
    new_room->room_availability = room_availability;
    return new_room;
}

void destroy_room(room *room) {
    free(room->room_type);
    free(room);
}

void add_room_to_hotel(hotel *hotel, room *room) {
    hotel->rooms[hotel->num_rooms] = *room;
    hotel->num_rooms++;
}

void remove_room_from_hotel(hotel *hotel, int room_number) {
    for (int i = 0; i < hotel->num_rooms; i++) {
        if (hotel->rooms[i].room_number == room_number) {
            hotel->num_rooms--;
            for (int j = i; j < hotel->num_rooms; j++) {
                hotel->rooms[j] = hotel->rooms[j + 1];
            }
            break;
        }
    }
}

void print_hotel(hotel *hotel) {
    printf("Hotel Name: %s\n", hotel->hotel_name);
    printf("Hotel Address: %s\n", hotel->hotel_address);
    printf("Hotel Phone: %s\n", hotel->hotel_phone);
    printf("Rooms:\n");
    for (int i = 0; i < hotel->num_rooms; i++) {
        printf("\tRoom Number: %d\n", hotel->rooms[i].room_number);
        printf("\tRoom Type: %s\n", hotel->rooms[i].room_type);
        printf("\tRoom Price: $%.2f\n", hotel->rooms[i].room_price);
        printf("\tRoom Availability: ");
        if (hotel->rooms[i].room_availability == 1) {
            printf("Available\n");
        } else {
            printf("Unavailable\n");
        }
    }
}

int main() {
    // Create a new hotel
    hotel *hotel = create_hotel("The Grand Hotel", "123 Main Street", "555-1212", 10);

    // Add some rooms to the hotel
    add_room_to_hotel(hotel, create_room(1, "Standard", 100.00, 1));
    add_room_to_hotel(hotel, create_room(2, "Deluxe", 150.00, 1));
    add_room_to_hotel(hotel, create_room(3, "Suite", 200.00, 1));
    add_room_to_hotel(hotel, create_room(4, "Presidential", 250.00, 0));

    // Print the hotel information
    print_hotel(hotel);

    // Remove a room from the hotel
    remove_room_from_hotel(hotel, 4);

    // Print the hotel information again
    print_hotel(hotel);

    // Destroy the hotel
    destroy_hotel(hotel);

    return 0;
}