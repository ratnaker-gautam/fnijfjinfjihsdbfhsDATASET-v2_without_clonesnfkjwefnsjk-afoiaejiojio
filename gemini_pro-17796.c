//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: Alan Turing
/*
 * Hotel Management System (HMS)
 *
 * This program simulates a hotel management system. It allows the user to:
 *
 * - Add new guests
 * - Check in guests
 * - Check out guests
 * - View a list of all guests
 * - View a list of all reservations
 * - Cancel a reservation
 *
 * The program is written in a Turing-esque style, with a focus on simplicity and readability.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The maximum number of guests that the hotel can hold
#define MAX_GUESTS 100

// The maximum number of reservations that the hotel can hold
#define MAX_RESERVATIONS 100

// The structure of a guest
typedef struct guest {
    char name[50];
    char address[100];
    char phone_number[20];
    char email_address[50];
} guest;

// The structure of a reservation
typedef struct reservation {
    char guest_name[50];
    char check_in_date[20];
    char check_out_date[20];
    int room_number;
} reservation;

// The array of guests
guest guests[MAX_GUESTS];

// The array of reservations
reservation reservations[MAX_RESERVATIONS];

// The current number of guests
int num_guests = 0;

// The current number of reservations
int num_reservations = 0;

// The main function
int main() {
    // The main loop
    while (1) {
        // Print the main menu
        printf("Hotel Management System\n");
        printf("----------------------\n");
        printf("1. Add new guest\n");
        printf("2. Check in guest\n");
        printf("3. Check out guest\n");
        printf("4. View a list of all guests\n");
        printf("5. View a list of all reservations\n");
        printf("6. Cancel a reservation\n");
        printf("7. Quit\n");

        // Get the user's choice
        int choice;
        scanf("%d", &choice);

        // Process the user's choice
        switch (choice) {
            case 1:
                // Add a new guest
                add_guest();
                break;

            case 2:
                // Check in a guest
                check_in_guest();
                break;

            case 3:
                // Check out a guest
                check_out_guest();
                break;

            case 4:
                // View a list of all guests
                view_guests();
                break;

            case 5:
                // View a list of all reservations
                view_reservations();
                break;

            case 6:
                // Cancel a reservation
                cancel_reservation();
                break;

            case 7:
                // Quit the program
                return 0;

            default:
                // Invalid choice
                printf("Invalid choice\n");
                break;
        }
    }

    return 0;
}

// The add_guest function
void add_guest() {
    // Get the guest's information
    printf("Enter the guest's name: ");
    scanf("%s", guests[num_guests].name);

    printf("Enter the guest's address: ");
    scanf("%s", guests[num_guests].address);

    printf("Enter the guest's phone number: ");
    scanf("%s", guests[num_guests].phone_number);

    printf("Enter the guest's email address: ");
    scanf("%s", guests[num_guests].email_address);

    // Increment the number of guests
    num_guests++;
}

// The check_in_guest function
void check_in_guest() {
    // Get the guest's name
    char guest_name[50];
    printf("Enter the guest's name: ");
    scanf("%s", guest_name);

    // Find the guest in the array of guests
    int guest_index = -1;
    for (int i = 0; i < num_guests; i++) {
        if (strcmp(guests[i].name, guest_name) == 0) {
            guest_index = i;
            break;
        }
    }

    // If the guest was not found, print an error message
    if (guest_index == -1) {
        printf("Guest not found\n");
        return;
    }

    // Get the check-in date
    char check_in_date[20];
    printf("Enter the check-in date: ");
    scanf("%s", check_in_date);

    // Get the check-out date
    char check_out_date[20];
    printf("Enter the check-out date: ");
    scanf("%s", check_out_date);

    // Get the room number
    int room_number;
    printf("Enter the room number: ");
    scanf("%d", &room_number);

    // Create a new reservation
    reservation reservation;
    strcpy(reservation.guest_name, guest_name);
    strcpy(reservation.check_in_date, check_in_date);
    strcpy(reservation.check_out_date, check_out_date);
    reservation.room_number = room_number;

    // Add the reservation to the array of reservations
    reservations[num_reservations] = reservation;

    // Increment the number of reservations
    num_reservations++;
}

// The check_out_guest function
void check_out_guest() {
    // Get the guest's name
    char guest_name[50];
    printf("Enter the guest's name: ");
    scanf("%s", guest_name);

    // Find the guest's reservation in the array of reservations
    int reservation_index = -1;
    for (int i = 0; i < num_reservations; i++) {
        if (strcmp(reservations[i].guest_name, guest_name) == 0) {
            reservation_index = i;
            break;
        }
    }

    // If the guest's reservation was not found, print an error message
    if (reservation_index == -1) {
        printf("Guest's reservation not found\n");
        return;
    }

    // Remove the guest's reservation from the array of reservations
    for (int i = reservation_index; i < num_reservations - 1; i++) {
        reservations[i] = reservations[i + 1];
    }

    // Decrement the number of reservations
    num_reservations--;
}

// The view_guests function
void view_guests() {
    // Print the list of guests
    printf("Guests:\n");
    for (int i = 0; i < num_guests; i++) {
        printf("%s\n", guests[i].name);
    }
}

// The view_reservations function
void view_reservations() {
    // Print the list of reservations
    printf("Reservations:\n");
    for (int i = 0; i < num_reservations; i++) {
        printf("%s, %s, %s, %d\n", reservations[i].guest_name, reservations[i].check_in_date, reservations[i].check_out_date, reservations[i].room_number);
    }
}

// The cancel_reservation function
void cancel_reservation() {
    // Get the guest's name
    char guest_name[50];
    printf("Enter the guest's name: ");
    scanf("%s", guest_name);

    // Find the guest's reservation in the array of reservations
    int reservation_index = -1;
    for (int i = 0; i < num_reservations; i++) {
        if (strcmp(reservations[i].guest_name, guest_name) == 0) {
            reservation_index = i;
            break;
        }
    }

    // If the guest's reservation was not found, print an error message
    if (reservation_index == -1) {
        printf("Guest's reservation not found\n");
        return;
    }

    // Remove the guest's reservation from the array of reservations
    for (int i = reservation_index; i < num_reservations - 1; i++) {
        reservations[i] = reservations[i + 1];
    }

    // Decrement the number of reservations
    num_reservations--;
}