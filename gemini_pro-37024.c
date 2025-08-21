//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int room_number;
    char *room_type;
    double price;
    int availability;
} room;

typedef struct {
    char *name;
    char *address;
    char *phone_number;
    room *rooms;
    int num_rooms;
} hotel;

hotel *create_hotel(char *name, char *address, char *phone_number, int num_rooms) {
    hotel *new_hotel = malloc(sizeof(hotel));
    new_hotel->name = malloc(strlen(name) + 1);
    strcpy(new_hotel->name, name);
    new_hotel->address = malloc(strlen(address) + 1);
    strcpy(new_hotel->address, address);
    new_hotel->phone_number = malloc(strlen(phone_number) + 1);
    strcpy(new_hotel->phone_number, phone_number);
    new_hotel->rooms = malloc(sizeof(room) * num_rooms);
    new_hotel->num_rooms = num_rooms;
    return new_hotel;
}

void destroy_hotel(hotel *hotel) {
    free(hotel->name);
    free(hotel->address);
    free(hotel->phone_number);
    for (int i = 0; i < hotel->num_rooms; i++) {
        free(hotel->rooms[i].room_type);
    }
    free(hotel->rooms);
    free(hotel);
}

room *create_room(int room_number, char *room_type, double price, int availability) {
    room *new_room = malloc(sizeof(room));
    new_room->room_number = room_number;
    new_room->room_type = malloc(strlen(room_type) + 1);
    strcpy(new_room->room_type, room_type);
    new_room->price = price;
    new_room->availability = availability;
    return new_room;
}

void destroy_room(room *room) {
    free(room->room_type);
    free(room);
}

void add_room_to_hotel(hotel *hotel, room *room) {
    hotel->rooms[hotel->num_rooms++] = *room;
}

void remove_room_from_hotel(hotel *hotel, int room_number) {
    for (int i = 0; i < hotel->num_rooms; i++) {
        if (hotel->rooms[i].room_number == room_number) {
            for (int j = i; j < hotel->num_rooms - 1; j++) {
                hotel->rooms[j] = hotel->rooms[j + 1];
            }
            hotel->num_rooms--;
            break;
        }
    }
}

void print_hotel(hotel *hotel) {
    printf("Hotel: %s\n", hotel->name);
    printf("Address: %s\n", hotel->address);
    printf("Phone number: %s\n", hotel->phone_number);
    printf("Rooms:\n");
    for (int i = 0; i < hotel->num_rooms; i++) {
        printf(" - Room %d: %s, $%.2f, availability: %d\n",
               hotel->rooms[i].room_number,
               hotel->rooms[i].room_type,
               hotel->rooms[i].price,
               hotel->rooms[i].availability);
    }
}

int main() {
    hotel *hotel = create_hotel("The Grand Hotel", "123 Main Street", "555-1212", 10);

    room *room1 = create_room(101, "Standard", 100.00, 1);
    room *room2 = create_room(102, "Deluxe", 150.00, 1);
    room *room3 = create_room(103, "Suite", 200.00, 0);

    add_room_to_hotel(hotel, room1);
    add_room_to_hotel(hotel, room2);
    add_room_to_hotel(hotel, room3);

    print_hotel(hotel);

    remove_room_from_hotel(hotel, 103);

    print_hotel(hotel);

    destroy_room(room1);
    destroy_room(room2);
    destroy_room(room3);
    destroy_hotel(hotel);

    return 0;
}