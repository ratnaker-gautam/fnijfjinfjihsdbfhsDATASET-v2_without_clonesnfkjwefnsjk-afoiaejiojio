//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_GUESTS 20
#define NAME_LENGTH 50
#define MAX_FACILITIES 5

typedef struct {
    int room_number;
    int occupied;
    char guest_name[NAME_LENGTH];
} Room;

typedef struct {
    int id;
    char name[NAME_LENGTH];
    char facilities[MAX_FACILITIES][NAME_LENGTH];
} Hotel;

void initializeHotel(Hotel *hotel) {
    hotel->id = 1;
    strcpy(hotel->name, "The Last Haven");
    strcpy(hotel->facilities[0], "Water Purifier");
    strcpy(hotel->facilities[1], "Solar Power");
    strcpy(hotel->facilities[2], "Food Storage");
    strcpy(hotel->facilities[3], "Medical Bay");
    strcpy(hotel->facilities[4], "Defense Perimeter");
}

void initializeRooms(Room rooms[], int count) {
    for (int i = 0; i < count; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].occupied = 0;
        strcpy(rooms[i].guest_name, "");
    }
}

void displayRooms(Room rooms[], int count) {
    printf("Room Status:\n");
    for (int i = 0; i < count; i++) {
        printf("Room %d: %s\n", rooms[i].room_number, rooms[i].occupied ? "Occupied" : "Available");
        if (rooms[i].occupied) {
            printf("   Guest: %s\n", rooms[i].guest_name);
        }
    }
}

int checkAvailability(Room rooms[], int count) {
    for (int i = 0; i < count; i++) {
        if (!rooms[i].occupied) {
            return i;  // Return the index of the first available room.
        }
    }
    return -1;  // All rooms occupied.
}

void bookRoom(Room rooms[], int count, const char *guest_name) {
    int available_room = checkAvailability(rooms, count);
    if (available_room != -1) {
        rooms[available_room].occupied = 1;
        strcpy(rooms[available_room].guest_name, guest_name);
        printf("Room %d booked for %s.\n", rooms[available_room].room_number, guest_name);
    } else {
        printf("No rooms available for %s. Please try again later.\n", guest_name);
    }
}

void releaseRoom(Room rooms[], int room_number) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].room_number == room_number && rooms[i].occupied) {
            rooms[i].occupied = 0;
            strcpy(rooms[i].guest_name, "");
            printf("Room %d has been released.\n", room_number);
            return;
        }
    }
    printf("Room %d is either invalid or not occupied.\n", room_number);
}

void displayHotelInfo(Hotel hotel) {
    printf("Welcome to %s\n", hotel.name);
    printf("Facilities:\n");
    for (int i = 0; i < MAX_FACILITIES; i++) {
        if (strlen(hotel.facilities[i]) > 0) {
            printf("- %s\n", hotel.facilities[i]);
        }
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    Hotel hotel;
    char guest_name[NAME_LENGTH];
    int option, room_number;

    initializeHotel(&hotel);
    initializeRooms(rooms, MAX_ROOMS);
    
    while (1) {
        printf("\nPost-Apocalyptic Hotel Management System\n");
        printf("1. View Rooms\n");
        printf("2. Book Room\n");
        printf("3. Release Room\n");
        printf("4. View Hotel Info\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &option);
        
        switch (option) {
            case 1:
                displayRooms(rooms, MAX_ROOMS);
                break;
            case 2:
                printf("Enter guest name: ");
                scanf(" %[^\n]s", guest_name);  // Read string with spaces.
                bookRoom(rooms, MAX_ROOMS, guest_name);
                break;
            case 3:
                printf("Enter room number to release: ");
                scanf("%d", &room_number);
                releaseRoom(rooms, room_number);
                break;
            case 4:
                displayHotelInfo(hotel);
                break;
            case 5:
                printf("Exiting the Hotel Management System. Stay safe!\n");
                exit(0);
            default:
                printf("Invalid option. Try again.\n");
        }
    }

    return 0;
}