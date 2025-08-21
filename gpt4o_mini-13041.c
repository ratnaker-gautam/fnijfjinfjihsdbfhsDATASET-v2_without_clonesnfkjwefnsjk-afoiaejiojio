//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define FILENAME "hotel_data.txt"
#define ROOM_TYPE_LEN 30
#define NAME_LEN 50

typedef struct {
    int room_number;
    char room_type[ROOM_TYPE_LEN];
    int is_booked;
} Room;

Room rooms[MAX_ROOMS];
int total_rooms = 0;

// Function to initialize the hotel rooms
void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        snprintf(rooms[i].room_type, ROOM_TYPE_LEN, "Standard Room");
        rooms[i].is_booked = 0;
    }
    total_rooms = MAX_ROOMS;
}

// Function to display available rooms
void display_available_rooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < total_rooms; i++) {
        if (!rooms[i].is_booked) {
            printf("Room Number: %d, Room Type: %s\n", rooms[i].room_number, rooms[i].room_type);
        }
    }
}

// Function to book a room
void book_room(int room_number, const char *guest_name) {
    if (room_number <= 0 || room_number > total_rooms) {
        printf("Room number out of range!\n");
        return;
    }
    
    if (rooms[room_number - 1].is_booked) {
        printf("Room %d is already booked!\n", room_number);
        return;
    }

    rooms[room_number - 1].is_booked = 1;

    // Store booking information in file
    FILE *file = fopen(FILENAME, "a");
    if (file) {
        fprintf(file, "Room Number: %d, Guest Name: %s\n", room_number, guest_name);
        fclose(file);
        printf("Room %d booked successfully for %s.\n", room_number, guest_name);
    } else {
        printf("Error opening file!\n");
    }
}

// Function to read and display booking information from file
void display_bookings() {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        printf("No bookings found.\n");
        return;
    }

    char line[100];
    printf("Current Bookings:\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

// Main function to run the system
int main() {
    int choice, room_number;
    char guest_name[NAME_LEN];

    initialize_rooms();

    while (1) {
        printf("\n--- Hotel Management System ---\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Display Current Bookings\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_available_rooms();
                break;
            case 2:
                printf("Enter Room Number to Book: ");
                scanf("%d", &room_number);
                printf("Enter Guest Name: ");
                scanf("%s", guest_name);
                book_room(room_number, guest_name);
                break;
            case 3:
                display_bookings();
                break;
            case 4:
                printf("Exiting the system.\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}