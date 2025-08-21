//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: accurate
/*
 * Hotel Management System
 *
 * This program allows users to manage a hotel's rooms and guests.
 * It allows users to create, modify, and delete guests, as well as check in and check out guests.
 * It also allows users to view the status of the hotel's rooms and guests.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 100

// Structure to represent a guest
typedef struct {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    int room_number;
} Guest;

// Structure to represent a room
typedef struct {
    int number;
    int occupied;
    int beds;
    int guests[MAX_GUESTS];
} Room;

// Array of rooms
Room rooms[MAX_ROOMS];

// Function to create a new guest
void create_guest(Guest *guest) {
    printf("Enter guest name: ");
    scanf("%s", guest->name);
    printf("Enter guest address: ");
    scanf("%s", guest->address);
    printf("Enter guest phone number: ");
    scanf("%s", guest->phone);
    printf("Enter guest email: ");
    scanf("%s", guest->email);
}

// Function to modify a guest
void modify_guest(Guest *guest) {
    printf("Enter new guest name: ");
    scanf("%s", guest->name);
    printf("Enter new guest address: ");
    scanf("%s", guest->address);
    printf("Enter new guest phone number: ");
    scanf("%s", guest->phone);
    printf("Enter new guest email: ");
    scanf("%s", guest->email);
}

// Function to delete a guest
void delete_guest(Guest *guest) {
    int i;
    for (i = 0; i < MAX_GUESTS; i++) {
        if (guest->room_number == rooms[i].number) {
            rooms[i].occupied = 0;
            rooms[i].guests[i] = 0;
        }
    }
}

// Function to check in a guest
void check_in(Guest *guest) {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].occupied == 0) {
            rooms[i].occupied = 1;
            rooms[i].guests[i] = guest->room_number;
            break;
        }
    }
}

// Function to check out a guest
void check_out(Guest *guest) {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].number == guest->room_number) {
            rooms[i].occupied = 0;
            rooms[i].guests[i] = 0;
            break;
        }
    }
}

// Function to view the status of a room
void view_room(int room_number) {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].number == room_number) {
            printf("Room %d is occupied by guest %d\n", rooms[i].number, rooms[i].guests[i]);
            break;
        }
    }
}

// Function to view the status of all rooms
void view_all_rooms() {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d is occupied by guest %d\n", rooms[i].number, rooms[i].guests[i]);
    }
}

int main() {
    int choice;
    Guest guest;

    // Initialize the rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].number = i + 1;
        rooms[i].occupied = 0;
        rooms[i].beds = 1;
    }

    // Main menu
    while (1) {
        printf("Welcome to the hotel management system\n");
        printf("1. Create a new guest\n");
        printf("2. Modify a guest\n");
        printf("3. Delete a guest\n");
        printf("4. Check in a guest\n");
        printf("5. Check out a guest\n");
        printf("6. View the status of a room\n");
        printf("7. View the status of all rooms\n");
        printf("8. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create_guest(&guest);
                break;
            case 2:
                modify_guest(&guest);
                break;
            case 3:
                delete_guest(&guest);
                break;
            case 4:
                check_in(&guest);
                break;
            case 5:
                check_out(&guest);
                break;
            case 6:
                view_room(guest.room_number);
                break;
            case 7:
                view_all_rooms();
                break;
            case 8:
                return 0;
            default:
                printf("Invalid choice\n");
                break;
        }
    }

    return 0;
}