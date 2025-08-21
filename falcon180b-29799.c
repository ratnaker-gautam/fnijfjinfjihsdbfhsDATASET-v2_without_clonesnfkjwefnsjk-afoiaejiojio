//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100
#define MAX_ROOM_TYPES 10

typedef struct {
    int room_number;
    char guest_name[50];
    int room_type;
    int days_stayed;
    double total_cost;
} Guest;

typedef struct {
    int room_type_id;
    char room_type_name[50];
    double cost_per_day;
} RoomType;

typedef struct {
    RoomType room_types[MAX_ROOM_TYPES];
    Guest guests[MAX_GUESTS];
    int num_rooms;
    int num_guests;
} Hotel;

void initialize_hotel(Hotel *hotel) {
    hotel->num_rooms = 0;
    hotel->num_guests = 0;
}

void add_room(Hotel *hotel, int room_type_id, double cost_per_day) {
    RoomType room_type = {
       .room_type_id = room_type_id,
       .room_type_name = "Room Type",
       .cost_per_day = cost_per_day
    };
    hotel->room_types[hotel->num_rooms++] = room_type;
}

void add_guest(Hotel *hotel, int room_number, char *guest_name, int room_type_id, int days_stayed) {
    Guest guest = {
       .room_number = room_number,
       .guest_name = guest_name,
       .room_type = room_type_id,
       .days_stayed = days_stayed,
       .total_cost = 0.0
    };
    for (int i = 0; i < hotel->num_rooms; i++) {
        if (hotel->room_types[i].room_type_id == room_type_id) {
            guest.total_cost = hotel->room_types[i].cost_per_day * days_stayed;
            break;
        }
    }
    hotel->guests[hotel->num_guests++] = guest;
}

void print_guests(Hotel *hotel) {
    printf("Guest List:\n");
    for (int i = 0; i < hotel->num_guests; i++) {
        printf("%d. %s - Room Type: %s - Cost: $%.2f - Days Stayed: %d\n",
               i+1,
               hotel->guests[i].guest_name,
               hotel->room_types[hotel->guests[i].room_type].room_type_name,
               hotel->guests[i].total_cost,
               hotel->guests[i].days_stayed);
    }
}

int main() {
    Hotel hotel;
    initialize_hotel(&hotel);

    add_room(&hotel, 1, 50.0);
    add_room(&hotel, 2, 75.0);
    add_room(&hotel, 3, 100.0);

    add_guest(&hotel, 101, "John Doe", 1, 3);
    add_guest(&hotel, 102, "Jane Doe", 2, 2);
    add_guest(&hotel, 103, "Bob Smith", 3, 1);

    print_guests(&hotel);

    return 0;
}