//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store hotel room details
typedef struct room {
    int room_number;
    char room_type; // S or D for single or double
    int availability; // 0 or 1 for available or booked
    float price;
} room;

// Function to display the room details
void display_room(room r) {
    printf("Room Number: %d\n", r.room_number);
    printf("Room Type: %c\n", r.room_type);
    printf("Availability: %s\n", r.availability ? "Available" : "Booked");
    printf("Price: %.2f\n", r.price);
    printf("\n");
}

// Function to book a room
void book_room(room *r) {
    if (r->availability) {
        r->availability = 0;
        printf("Room booked successfully!\n");
    } else {
        printf("Sorry, room is not available.\n");
    }
}

// Function to cancel a booking
void cancel_booking(room *r) {
    if (!r->availability) {
        r->availability = 1;
        printf("Booking cancelled successfully!\n");
    } else {
        printf("Sorry, room is not booked.\n");
    }
}

// Main function
int main() {
    // Array of rooms
    room rooms[] = {
        {101, 'S', 1, 1000.00},
        {102, 'D', 1, 1500.00},
        {103, 'S', 0, 1000.00},
        {104, 'D', 0, 1500.00},
        {105, 'S', 1, 1000.00},
    };

    // Number of rooms
    int num_rooms = sizeof(rooms) / sizeof(rooms[0]);

    // Display the room details
    printf("Available Rooms:\n");
    for (int i = 0; i < num_rooms; i++) {
        display_room(rooms[i]);
    }

    // Get the user's choice
    int choice;
    do {
        printf("\n1. Book a room\n2. Cancel a booking\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Get the room number
                int room_number;
                printf("Enter the room number: ");
                scanf("%d", &room_number);

                // Find the room
                room *r = NULL;
                for (int i = 0; i < num_rooms; i++) {
                    if (rooms[i].room_number == room_number) {
                        r = &rooms[i];
                        break;
                    }
                }

                // Book the room
                if (r) {
                    book_room(r);
                } else {
                    printf("Invalid room number.\n");
                }
                break;

            case 2:
                // Get the room number
                printf("Enter the room number: ");
                scanf("%d", &room_number);

                // Find the room
                r = NULL;
                for (int i = 0; i < num_rooms; i++) {
                    if (rooms[i].room_number == room_number) {
                        r = &rooms[i];
                        break;
                    }
                }

                // Cancel the booking
                if (r) {
                    cancel_booking(r);
                } else {
                    printf("Invalid room number.\n");
                }
                break;

            case 3:
                // Exit the program
                printf("Thank you for using the hotel management system.\n");
                break;

            default:
                // Invalid choice
                printf("Invalid choice. Please enter a valid number.\n");
        }
    } while (choice != 3);

    return 0;
}