//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int room_number;
    char guest_name[NAME_LENGTH];
    int is_occupied; // 0 = empty, 1 = occupied
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int total_rooms;
    int available_rooms;
} Hotel;

void initialize_hotel(Hotel* hotel, int total_rooms) {
    hotel->total_rooms = total_rooms;
    hotel->available_rooms = total_rooms;
    for (int i = 0; i < total_rooms; i++) {
        hotel->rooms[i].room_number = i + 1;
        hotel->rooms[i].is_occupied = 0;
        strcpy(hotel->rooms[i].guest_name, "");
    }
}

void display_rooms(Hotel* hotel) {
    printf("\nRoom Number | Guest Name          | Status\n");
    printf("-------------------------------------------\n");
    for (int i = 0; i < hotel->total_rooms; i++) {
        printf("%12d | %-20s | %s\n", 
               hotel->rooms[i].room_number, 
               hotel->rooms[i].guest_name,
               hotel->rooms[i].is_occupied ? "Occupied" : "Available");
    }
    printf("-------------------------------------------\n");
}

void check_in(Hotel* hotel, int room_number, const char* guest_name) {
    if (room_number < 1 || room_number > hotel->total_rooms) {
        printf("Invalid room number!\n");
        return;
    }
    
    Room* room = &hotel->rooms[room_number - 1];
    if (room->is_occupied) {
        printf("Room %d is already occupied!\n", room_number);
    } else {
        room->is_occupied = 1;
        strcpy(room->guest_name, guest_name);
        hotel->available_rooms--;
        printf("Checked in guest %s to room %d\n", guest_name, room_number);
    }
}

void check_out(Hotel* hotel, int room_number) {
    if (room_number < 1 || room_number > hotel->total_rooms) {
        printf("Invalid room number!\n");
        return;
    }
    
    Room* room = &hotel->rooms[room_number - 1];
    if (!room->is_occupied) {
        printf("Room %d is already empty!\n", room_number);
    } else {
        room->is_occupied = 0;
        strcpy(room->guest_name, "");
        hotel->available_rooms++;
        printf("Checked out from room %d\n", room_number);
    }
}

void display_available_rooms(Hotel* hotel) {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < hotel->total_rooms; i++) {
        if (!hotel->rooms[i].is_occupied) {
            printf("Room %d is available\n", hotel->rooms[i].room_number);
        }
    }
}

int main() {
    Hotel hotel;
    initialize_hotel(&hotel, MAX_ROOMS);
    int choice, room_number;
    char guest_name[NAME_LENGTH];

    do {
        printf("\nHotel Management System\n");
        printf("1. Display Rooms\n");
        printf("2. Check In\n");
        printf("3. Check Out\n");
        printf("4. Display Available Rooms\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_rooms(&hotel);
                break;

            case 2:
                printf("Enter Room Number for Check In: ");
                scanf("%d", &room_number);
                printf("Enter Guest Name: ");
                scanf(" %[^\n]%*c", guest_name); // allows spaces in guest name
                check_in(&hotel, room_number, guest_name);
                break;

            case 3:
                printf("Enter Room Number for Check Out: ");
                scanf("%d", &room_number);
                check_out(&hotel, room_number);
                break;

            case 4:
                display_available_rooms(&hotel);
                break;

            case 5:
                printf("Exiting the system. Thank you!\n");
                break;

            default:
                printf("Invalid option! Please try again.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}