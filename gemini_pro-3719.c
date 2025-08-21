//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ROOMS 100  // Maximum number of rooms in the hotel
#define MAX_GUESTS 500 // Maximum number of guests in the hotel

// Structures
typedef struct {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
} Guest;

typedef struct {
    int room_number;
    Guest guest;
    bool occupied;
} Room;

// Function prototypes
void check_in(Room rooms[], int num_rooms);
void check_out(Room rooms[], int num_rooms);
void display_rooms(Room rooms[], int num_rooms);
void search_guest(Room rooms[], int num_rooms);
void generate_report(Room rooms[], int num_rooms);

int main() {
    // Create an array of rooms
    Room rooms[MAX_ROOMS];

    // Initialize the rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].occupied = false;
    }

    // Main menu
    int choice;
    while (true) {
        printf("\n***** Hotel Management System *****\n");
        printf("1. Check In\n");
        printf("2. Check Out\n");
        printf("3. Display Rooms\n");
        printf("4. Search Guest\n");
        printf("5. Generate Report\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                check_in(rooms, MAX_ROOMS);
                break;
            case 2:
                check_out(rooms, MAX_ROOMS);
                break;
            case 3:
                display_rooms(rooms, MAX_ROOMS);
                break;
            case 4:
                search_guest(rooms, MAX_ROOMS);
                break;
            case 5:
                generate_report(rooms, MAX_ROOMS);
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void check_in(Room rooms[], int num_rooms) {
    // Get guest information
    Guest guest;
    printf("Enter guest name: ");
    scanf("%s", guest.name);
    printf("Enter guest address: ");
    scanf("%s", guest.address);
    printf("Enter guest phone number: ");
    scanf("%s", guest.phone);
    printf("Enter guest email: ");
    scanf("%s", guest.email);

    // Find an empty room
    int room_number = 0;
    for (int i = 0; i < num_rooms; i++) {
        if (!rooms[i].occupied) {
            room_number = rooms[i].room_number;
            break;
        }
    }

    // Check if a room is available
    if (room_number == 0) {
        printf("Sorry, no rooms are available at this time.\n");
        return;
    }

    // Assign the room to the guest
    rooms[room_number - 1].guest = guest;
    rooms[room_number - 1].occupied = true;

    // Display the room number
    printf("Guest checked in to room %d.\n", room_number);
}

void check_out(Room rooms[], int num_rooms) {
    // Get room number
    int room_number;
    printf("Enter room number: ");
    scanf("%d", &room_number);

    // Check if the room is occupied
    if (!rooms[room_number - 1].occupied) {
        printf("Room is already empty.\n");
        return;
    }

    // Check out the guest
    rooms[room_number - 1].occupied = false;

    // Display the message
    printf("Guest checked out of room %d.\n", room_number);
}

void display_rooms(Room rooms[], int num_rooms) {
    // Display the header
    printf("%-10s %-20s %-15s %-15s\n", "Room", "Guest Name", "Phone", "Email");

    // Display the rooms
    for (int i = 0; i < num_rooms; i++) {
        if (rooms[i].occupied) {
            printf("%-10d %-20s %-15s %-15s\n", rooms[i].room_number, rooms[i].guest.name, rooms[i].guest.phone, rooms[i].guest.email);
        }
    }
}

void search_guest(Room rooms[], int num_rooms) {
    // Get guest name
    char name[50];
    printf("Enter guest name: ");
    scanf("%s", name);

    // Search for the guest
    int room_number = 0;
    for (int i = 0; i < num_rooms; i++) {
        if (rooms[i].occupied && strcmp(rooms[i].guest.name, name) == 0) {
            room_number = rooms[i].room_number;
            break;
        }
    }

    // Display the result
    if (room_number == 0) {
        printf("Guest not found.\n");
    } else {
        printf("Guest found in room %d.\n", room_number);
    }
}

void generate_report(Room rooms[], int num_rooms) {
    // Open a file for writing
    FILE *fp = fopen("report.txt", "w");

    // Write the header
    fprintf(fp, "%-10s %-20s %-15s %-15s\n", "Room", "Guest Name", "Phone", "Email");

    // Write the rooms
    for (int i = 0; i < num_rooms; i++) {
        if (rooms[i].occupied) {
            fprintf(fp, "%-10d %-20s %-15s %-15s\n", rooms[i].room_number, rooms[i].guest.name, rooms[i].guest.phone, rooms[i].guest.email);
        }
    }

    // Close the file
    fclose(fp);

    // Display the message
    printf("Report generated successfully.\n");
}