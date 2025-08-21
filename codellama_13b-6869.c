//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: active
/*
 * Hotel Management System
 *
 * This program demonstrates a basic hotel management system in C.
 * It allows users to create, read, update, and delete hotel reservations.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for the hotel reservation
typedef struct {
    int id;
    char name[50];
    char email[50];
    int guests;
    char checkin_date[11];
    char checkout_date[11];
    int room_type;
    double price;
} HotelReservation;

// Define an array to store the hotel reservations
HotelReservation reservations[100];
int num_reservations = 0;

// Function to create a new hotel reservation
void create_reservation(int id, char name[], char email[], int guests, char checkin_date[], char checkout_date[], int room_type, double price) {
    // Check if the reservation id is already in use
    for (int i = 0; i < num_reservations; i++) {
        if (reservations[i].id == id) {
            printf("Reservation id already in use.\n");
            return;
        }
    }

    // Add the reservation to the array
    reservations[num_reservations].id = id;
    strcpy(reservations[num_reservations].name, name);
    strcpy(reservations[num_reservations].email, email);
    reservations[num_reservations].guests = guests;
    strcpy(reservations[num_reservations].checkin_date, checkin_date);
    strcpy(reservations[num_reservations].checkout_date, checkout_date);
    reservations[num_reservations].room_type = room_type;
    reservations[num_reservations].price = price;

    // Increment the number of reservations
    num_reservations++;
}

// Function to read a hotel reservation
void read_reservation(int id) {
    // Check if the reservation id is valid
    for (int i = 0; i < num_reservations; i++) {
        if (reservations[i].id == id) {
            printf("Reservation found.\n");
            printf("Name: %s\n", reservations[i].name);
            printf("Email: %s\n", reservations[i].email);
            printf("Guests: %d\n", reservations[i].guests);
            printf("Check-in date: %s\n", reservations[i].checkin_date);
            printf("Check-out date: %s\n", reservations[i].checkout_date);
            printf("Room type: %d\n", reservations[i].room_type);
            printf("Price: %lf\n", reservations[i].price);
            return;
        }
    }
    printf("Reservation not found.\n");
}

// Function to update a hotel reservation
void update_reservation(int id, char name[], char email[], int guests, char checkin_date[], char checkout_date[], int room_type, double price) {
    // Check if the reservation id is valid
    for (int i = 0; i < num_reservations; i++) {
        if (reservations[i].id == id) {
            // Update the reservation
            strcpy(reservations[i].name, name);
            strcpy(reservations[i].email, email);
            reservations[i].guests = guests;
            strcpy(reservations[i].checkin_date, checkin_date);
            strcpy(reservations[i].checkout_date, checkout_date);
            reservations[i].room_type = room_type;
            reservations[i].price = price;
            printf("Reservation updated successfully.\n");
            return;
        }
    }
    printf("Reservation not found.\n");
}

// Function to delete a hotel reservation
void delete_reservation(int id) {
    // Check if the reservation id is valid
    for (int i = 0; i < num_reservations; i++) {
        if (reservations[i].id == id) {
            // Delete the reservation
            for (int j = i; j < num_reservations - 1; j++) {
                reservations[j] = reservations[j + 1];
            }
            num_reservations--;
            printf("Reservation deleted successfully.\n");
            return;
        }
    }
    printf("Reservation not found.\n");
}

// Main function
int main() {
    // Create a new reservation
    create_reservation(1, "John Doe", "johndoe@example.com", 2, "2022-02-01", "2022-02-03", 1, 200.00);

    // Read a reservation
    read_reservation(1);

    // Update a reservation
    update_reservation(1, "Jane Doe", "janedoe@example.com", 3, "2022-02-02", "2022-02-04", 2, 300.00);

    // Delete a reservation
    delete_reservation(1);

    return 0;
}