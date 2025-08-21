//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 50

typedef struct {
    int room_number;
    char occupant_name[50];
    int is_occupied;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int total_rooms;
} Hotel;

void initialize_hotel(Hotel *hotel) {
    hotel->total_rooms = MAX_ROOMS;
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel->rooms[i].room_number = i + 1;
        hotel->rooms[i].is_occupied = 0; // 0 means the room is free
        strcpy(hotel->rooms[i].occupant_name, "None");
    }
}

void display_rooms(Hotel *hotel) {
    printf("Room Status at The Enchanted Inn:\n");
    for (int i = 0; i < hotel->total_rooms; i++) {
        if (hotel->rooms[i].is_occupied) {
            printf("Room %d: Occupied by %s\n", hotel->rooms[i].room_number, hotel->rooms[i].occupant_name);
        } else {
            printf("Room %d: Vacant\n", hotel->rooms[i].room_number);
        }
    }
}

void check_in(Hotel *hotel) {
    int room_number;
    char name[50];
    
    printf("Enter the name of the honorable guest: ");
    scanf("%s", name);
    printf("Enter the room number for the guest (1-%d): ", hotel->total_rooms);
    scanf("%d", &room_number);

    if (room_number < 1 || room_number > hotel->total_rooms) {
        printf("Room number is invalid. Please try again.\n");
        return;
    }

    if (hotel->rooms[room_number - 1].is_occupied) {
        printf("Alas! This room is already occupied by %s.\n", hotel->rooms[room_number - 1].occupant_name);
    } else {
        hotel->rooms[room_number - 1].is_occupied = 1;
        strcpy(hotel->rooms[room_number - 1].occupant_name, name);
        printf("Welcome, %s! You have checked into room %d.\n", name, room_number);
    }
}

void check_out(Hotel *hotel) {
    int room_number;

    printf("Enter the room number to check out (1-%d): ", hotel->total_rooms);
    scanf("%d", &room_number);

    if (room_number < 1 || room_number > hotel->total_rooms) {
        printf("Room number is invalid. Please try again.\n");
        return;
    }

    if (!hotel->rooms[room_number - 1].is_occupied) {
        printf("This room is not occupied.\n");
    } else {
        printf("Goodbye, %s! You have checked out of room %d.\n", hotel->rooms[room_number - 1].occupant_name, room_number);
        hotel->rooms[room_number - 1].is_occupied = 0;
        strcpy(hotel->rooms[room_number - 1].occupant_name, "None");
    }
}

int main() {
    Hotel my_hotel;
    int choice;

    initialize_hotel(&my_hotel);

    do {
        printf("\n--- The Enchanted Inn ---\n");
        printf("1. Check In\n");
        printf("2. Check Out\n");
        printf("3. Display Room Status\n");
        printf("4. Exit\n");
        printf("Select your noble quest (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                check_in(&my_hotel);
                break;
            case 2:
                check_out(&my_hotel);
                break;
            case 3:
                display_rooms(&my_hotel);
                break;
            case 4:
                printf("Farewell, brave traveler!\n");
                break;
            default:
                printf("Invalid choice. Please choose wisely.\n");
        }
    } while (choice != 4);

    return 0;
}