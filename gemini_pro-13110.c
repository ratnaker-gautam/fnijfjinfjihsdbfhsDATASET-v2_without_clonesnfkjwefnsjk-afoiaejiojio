//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 1000

// Define the data structures for rooms and guests
typedef struct {
    int room_number;
    char room_type; // 'S' for single, 'D' for double, 'Q' for queen, 'K' for king
    float room_price;
    int room_availability; // 0 for unavailable, 1 for available
} Room;

typedef struct {
    int guest_id;
    char guest_name[50];
    char guest_address[100];
    char guest_phone[20];
    char guest_email[50];
    int room_number;
    int check_in_date;
    int check_out_date;
} Guest;

// Declare the arrays to store rooms and guests
Room rooms[MAX_ROOMS];
Guest guests[MAX_GUESTS];

// Initialize the rooms and guests
void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].room_type = 'S';
        rooms[i].room_price = 100.00;
        rooms[i].room_availability = 1;
    }
}

void initialize_guests() {
    for (int i = 0; i < MAX_GUESTS; i++) {
        guests[i].guest_id = i + 1;
        strcpy(guests[i].guest_name, "");
        strcpy(guests[i].guest_address, "");
        strcpy(guests[i].guest_phone, "");
        strcpy(guests[i].guest_email, "");
        guests[i].room_number = 0;
        guests[i].check_in_date = 0;
        guests[i].check_out_date = 0;
    }
}

// Display the main menu
void display_main_menu() {
    printf("\n");
    printf("-------------------------------------------------------------------------------\n");
    printf("                               HOTEL MANAGEMENT SYSTEM\n");
    printf("-------------------------------------------------------------------------------\n");
    printf("1. Check In\n");
    printf("2. Check Out\n");
    printf("3. View Rooms\n");
    printf("4. View Guests\n");
    printf("5. Exit\n");
    printf("-------------------------------------------------------------------------------\n");
    printf("> ");
}

// Get the user's choice
int get_choice() {
    int choice;
    scanf("%d", &choice);
    return choice;
}

// Check in a guest
void check_in_guest() {
    // Get the guest's information
    printf("Enter guest's name: ");
    scanf("%s", guests[0].guest_name);
    printf("Enter guest's address: ");
    scanf("%s", guests[0].guest_address);
    printf("Enter guest's phone number: ");
    scanf("%s", guests[0].guest_phone);
    printf("Enter guest's email address: ");
    scanf("%s", guests[0].guest_email);

    // Get the room number
    printf("Enter room number: ");
    scanf("%d", &guests[0].room_number);

    // Get the check-in date
    printf("Enter check-in date (dd/mm/yyyy): ");
    scanf("%d/%d/%d", &guests[0].check_in_date, &guests[0].check_in_date + 1, &guests[0].check_in_date + 2);

    // Get the check-out date
    printf("Enter check-out date (dd/mm/yyyy): ");
    scanf("%d/%d/%d", &guests[0].check_out_date, &guests[0].check_out_date + 1, &guests[0].check_out_date + 2);
}

// Check out a guest
void check_out_guest() {
    // Get the room number
    printf("Enter room number: ");
    scanf("%d", &guests[0].room_number);

    // Set the room to available
    rooms[guests[0].room_number - 1].room_availability = 0;
}

// View the rooms
void view_rooms() {
    printf("-------------------------------------------------------------------------------\n");
    printf("                                  ROOMS\n");
    printf("-------------------------------------------------------------------------------\n");
    printf("Room Number  Room Type  Room Price  Room Availability\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d            %c          %.2f            %d\n", rooms[i].room_number, rooms[i].room_type, rooms[i].room_price, rooms[i].room_availability);
    }
    printf("-------------------------------------------------------------------------------\n");
}

// View the guests
void view_guests() {
    printf("-------------------------------------------------------------------------------\n");
    printf("                                   GUESTS\n");
    printf("-------------------------------------------------------------------------------\n");
    printf("Guest ID  Guest Name      Guest Address                Guest Phone  Guest Email \n");
    for (int i = 0; i < MAX_GUESTS; i++) {
        printf("%d  \t%s\t%s\t%s\t%s\n", i + 1, guests[i].guest_name, guests[i].guest_address, guests[i].guest_phone, guests[i].guest_email);
    }
    printf("-------------------------------------------------------------------------------\n");
}

// Main function
int main() {
    // Initialize the rooms and guests
    initialize_rooms();
    initialize_guests();

    // Display the main menu
    display_main_menu();

    // Get the user's choice
    int choice = get_choice();

    // Loop until the user exits
    while (choice != 5) {
        // Check the user's choice
        switch (choice) {
            case 1:
                check_in_guest();
                break;
            case 2:
                check_out_guest();
                break;
            case 3:
                view_rooms();
                break;
            case 4:
                view_guests();
                break;
            default:
                printf("Invalid choice. Please enter a number between 1 and 5.\n");
        }

        // Display the main menu again
        display_main_menu();

        // Get the user's choice
        choice = get_choice();
    }

    // Exit the program
    printf("Thank you for using the Hotel Management System.\n");
    return 0;
}