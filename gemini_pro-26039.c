//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 1000

// Define the room types
typedef enum {
    STANDARD,
    DELUXE,
    SUITE
} room_type;

// Define the guest status
typedef enum {
    CHECKED_IN,
    CHECKED_OUT
} guest_status;

// Define the hotel structure
typedef struct {
    int room_number;
    room_type type;
    double price;
    guest_status status;
    char name[50];
    char address[100];
    char phone_number[20];
} room;

// Define the hotel database
room hotel_database[MAX_ROOMS];

// Initialize the hotel database
void initialize_database() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel_database[i].room_number = i + 1;
        hotel_database[i].type = STANDARD;
        hotel_database[i].price = 100.0;
        hotel_database[i].status = CHECKED_OUT;
        strcpy(hotel_database[i].name, "");
        strcpy(hotel_database[i].address, "");
        strcpy(hotel_database[i].phone_number, "");
    }
}

// Display the main menu
void display_main_menu() {
    printf("Hotel Management System\n");
    printf("1. Check in a guest\n");
    printf("2. Check out a guest\n");
    printf("3. Display all guests\n");
    printf("4. Display all available rooms\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
}

// Check in a guest
void check_in_guest() {
    int room_number;
    char name[50];
    char address[100];
    char phone_number[20];

    // Get the room number
    printf("Enter the room number: ");
    scanf("%d", &room_number);

    // Check if the room is available
    if (hotel_database[room_number - 1].status == CHECKED_IN) {
        printf("The room is not available\n");
        return;
    }

    // Get the guest's name
    printf("Enter the guest's name: ");
    scanf("%s", name);

    // Get the guest's address
    printf("Enter the guest's address: ");
    scanf("%s", address);

    // Get the guest's phone number
    printf("Enter the guest's phone number: ");
    scanf("%s", phone_number);

    // Update the room database
    hotel_database[room_number - 1].status = CHECKED_IN;
    strcpy(hotel_database[room_number - 1].name, name);
    strcpy(hotel_database[room_number - 1].address, address);
    strcpy(hotel_database[room_number - 1].phone_number, phone_number);

    // Print a confirmation message
    printf("The guest has been checked in\n");
}

// Check out a guest
void check_out_guest() {
    int room_number;

    // Get the room number
    printf("Enter the room number: ");
    scanf("%d", &room_number);

    // Check if the room is occupied
    if (hotel_database[room_number - 1].status == CHECKED_OUT) {
        printf("The room is not occupied\n");
        return;
    }

    // Update the room database
    hotel_database[room_number - 1].status = CHECKED_OUT;
    strcpy(hotel_database[room_number - 1].name, "");
    strcpy(hotel_database[room_number - 1].address, "");
    strcpy(hotel_database[room_number - 1].phone_number, "");

    // Print a confirmation message
    printf("The guest has been checked out\n");
}

// Display all guests
void display_all_guests() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel_database[i].status == CHECKED_IN) {
            printf("Room number: %d\n", hotel_database[i].room_number);
            printf("Guest name: %s\n", hotel_database[i].name);
            printf("Guest address: %s\n", hotel_database[i].address);
            printf("Guest phone number: %s\n", hotel_database[i].phone_number);
            printf("\n");
        }
    }
}

// Display all available rooms
void display_all_available_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel_database[i].status == CHECKED_OUT) {
            printf("Room number: %d\n", hotel_database[i].room_number);
            printf("Room type: %s\n", hotel_database[i].type);
            printf("Room price: %f\n", hotel_database[i].price);
            printf("\n");
        }
    }
}

// Main function
int main() {
    // Initialize the hotel database
    initialize_database();

    // Display the main menu
    display_main_menu();

    // Get the user's choice
    int choice;
    scanf("%d", &choice);

    // Process the user's choice
    while (choice != 5) {
        switch (choice) {
            case 1:
                check_in_guest();
                break;
            case 2:
                check_out_guest();
                break;
            case 3:
                display_all_guests();
                break;
            case 4:
                display_all_available_rooms();
                break;
            default:
                printf("Invalid choice\n");
        }

        // Display the main menu
        display_main_menu();

        // Get the user's choice
        scanf("%d", &choice);
    }

    return 0;
}