//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms in the hotel
#define MAX_ROOMS 100

// Define the structure of a room
typedef struct Room {
    int room_number;
    char room_type[20];
    float room_price;
    int room_availability;
} Room;

// Define the structure of a guest
typedef struct Guest {
    char guest_name[50];
    char guest_address[100];
    char guest_phone[20];
    int guest_room_number;
    int guest_check_in_date;
    int guest_check_out_date;
} Guest;

// Initialize the hotel with some sample data
Room rooms[MAX_ROOMS] = {
    {101, "Standard", 100.00, 1},
    {102, "Deluxe", 150.00, 1},
    {103, "Suite", 200.00, 1},
    {104, "Presidential", 300.00, 1}
};

Guest guests[MAX_ROOMS] = {
    {"John Doe", "123 Main Street", "555-1212", 101, 20230301, 20230303},
    {"Jane Doe", "456 Elm Street", "555-1213", 102, 20230304, 20230306},
    {"Jack Doe", "789 Oak Street", "555-1214", 103, 20230307, 20230309}
};

// Main function
int main() {
    // Display the hotel welcome message
    printf("Welcome to the Hotel Management System!\n");

    // Prompt the user to select an option
    int option;
    do {
        printf("\nPlease select an option:\n");
        printf("1. View available rooms\n");
        printf("2. Book a room\n");
        printf("3. Check out a guest\n");
        printf("4. Exit\n");
        scanf("%d", &option);

        // Process the user's selection
        switch (option) {
            case 1:
                // Display the available rooms
                printf("\nAvailable Rooms:\n");
                for (int i = 0; i < MAX_ROOMS; i++) {
                    if (rooms[i].room_availability == 1) {
                        printf("Room %d: %s ($%.2f)\n", rooms[i].room_number, rooms[i].room_type, rooms[i].room_price);
                    }
                }
                break;
            case 2:
                // Book a room
                int room_number;
                printf("\nEnter the room number you want to book: ");
                scanf("%d", &room_number);

                // Check if the room is available
                if (rooms[room_number - 1].room_availability == 1) {
                    // Get the guest's details
                    char guest_name[50];
                    char guest_address[100];
                    char guest_phone[20];
                    int guest_check_in_date;
                    int guest_check_out_date;

                    printf("\nEnter your name: ");
                    scanf(" %[^\n]s", guest_name);
                    printf("Enter your address: ");
                    scanf(" %[^\n]s", guest_address);
                    printf("Enter your phone number: ");
                    scanf(" %[^\n]s", guest_phone);
                    printf("Enter your check-in date (YYYYMMDD): ");
                    scanf("%d", &guest_check_in_date);
                    printf("Enter your check-out date (YYYYMMDD): ");
                    scanf("%d", &guest_check_out_date);

                    // Create a new guest and add it to the list of guests
                    Guest new_guest = {
                        guest_name,
                        guest_address,
                        guest_phone,
                        room_number,
                        guest_check_in_date,
                        guest_check_out_date
                    };
                    guests[room_number - 1] = new_guest;

                    // Mark the room as unavailable
                    rooms[room_number - 1].room_availability = 0;

                    // Confirm the booking
                    printf("\nYour booking has been confirmed.\n");
                } else {
                    // Display an error message
                    printf("\nSorry, the room is not available.\n");
                }
                break;
            case 3:
                // Check out a guest
                int guest_room_number;
                printf("\nEnter the room number of the guest you want to check out: ");
                scanf("%d", &guest_room_number);

                // Find the guest by their room number
                int guest_index = -1;
                for (int i = 0; i < MAX_ROOMS; i++) {
                    if (guests[i].guest_room_number == guest_room_number) {
                        guest_index = i;
                        break;
                    }
                }

                // If the guest was found, check them out
                if (guest_index != -1) {
                    // Mark the room as available
                    rooms[guest_room_number - 1].room_availability = 1;

                    // Remove the guest from the list of guests
                    guests[guest_index] = (Guest){};

                    // Confirm the check-out
                    printf("\nThe guest has been checked out.\n");
                } else {
                    // Display an error message
                    printf("\nSorry, the guest was not found.\n");
                }
                break;
            case 4:
                // Exit the program
                printf("\nThank you for using the Hotel Management System. Goodbye!\n");
                break;
            default:
                // Display an error message
                printf("\nInvalid option. Please select a valid option.\n");
        }
    } while (option != 4);

    return 0;
}