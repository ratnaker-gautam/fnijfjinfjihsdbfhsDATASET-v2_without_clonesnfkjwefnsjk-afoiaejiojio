//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50
#define MAX_GUESTS_PER_ROOM 4

typedef struct {
    int room_number;
    int is_available;
} Room;

typedef struct {
    char name[MAX_NAME_LEN];
    int arrival_date;
    int departure_date;
    int num_guests;
    Room* room;
} Guest;

typedef struct Node {
    Guest guest;
    struct Node* next;
} Node;

Node* head = NULL;
Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].is_available = 1;
    }
}

void add_guest(Guest guest) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    new_node->guest = guest;
    new_node->next = head;
    head = new_node;
}

Guest get_next_available_room() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].is_available) {
            Room* room_ptr = &rooms[i];
            Guest guest = { .arrival_date = 0, .departure_date = 0, .num_guests = 0, .room = room_ptr };
            rooms[i].is_available = 0;
            return guest;
        }
    }
    // If all rooms are occupied, return an empty guest structure
    Guest guest = { .arrival_date = 0, .departure_date = 0, .num_guests = 0 };
    return guest;
}

void print_guests() {
    Node* current = head;
    while (current != NULL) {
        printf("Guest %s (%d-%d) in room %d with %d guests\n", current->guest.name, current->guest.arrival_date, current->guest.departure_date, current->guest.room->room_number, current->guest.num_guests);
        current = current->next;
    }
}

int main() {
    initialize_rooms();

    Guest new_guest;
    strcpy(new_guest.name, "John Doe");
    new_guest.arrival_date = 1;
    new_guest.departure_date = 3;
    new_guest.num_guests = 2;

    Guest available_room = get_next_available_room();
    if (available_room.arrival_date == 0) {
        printf("No available rooms.\n");
    } else {
        available_room = new_guest;
        add_guest(available_room);
        printf("Guest %s (%d-%d) booked room %d.\n", available_room.name, available_room.arrival_date, available_room.departure_date, available_room.room->room_number);
    }

    print_guests();

    return 0;
}