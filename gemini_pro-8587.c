//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    char address[100];
    int age;
    char gender;
} Guest;

typedef struct {
    int id;
    int room_number;
    char check_in_date[11];
    char check_out_date[11];
    int num_guests;
    Guest guests[10];
} Reservation;

// Function to create a new guest
Guest create_guest(int id, char *name, char *address, int age, char gender) {
    Guest guest;
    guest.id = id;
    strcpy(guest.name, name);
    strcpy(guest.address, address);
    guest.age = age;
    guest.gender = gender;
    return guest;
}

// Function to create a new reservation
Reservation create_reservation(int id, int room_number, char *check_in_date, char *check_out_date, int num_guests, Guest *guests) {
    Reservation reservation;
    reservation.id = id;
    reservation.room_number = room_number;
    strcpy(reservation.check_in_date, check_in_date);
    strcpy(reservation.check_out_date, check_out_date);
    reservation.num_guests = num_guests;
    memcpy(reservation.guests, guests, sizeof(Guest) * num_guests);
    return reservation;
}

// Function to print a guest
void print_guest(Guest guest) {
    printf("Guest ID: %d\n", guest.id);
    printf("Guest Name: %s\n", guest.name);
    printf("Guest Address: %s\n", guest.address);
    printf("Guest Age: %d\n", guest.age);
    printf("Guest Gender: %c\n", guest.gender);
}

// Function to print a reservation
void print_reservation(Reservation reservation) {
    printf("Reservation ID: %d\n", reservation.id);
    printf("Room Number: %d\n", reservation.room_number);
    printf("Check-In Date: %s\n", reservation.check_in_date);
    printf("Check-Out Date: %s\n", reservation.check_out_date);
    printf("Number of Guests: %d\n", reservation.num_guests);
    for (int i = 0; i < reservation.num_guests; i++) {
        print_guest(reservation.guests[i]);
    }
}

int main() {
    // Create a new guest
    Guest guest1 = create_guest(1, "John Doe", "123 Main Street", 30, 'M');

    // Create a new reservation
    Reservation reservation1 = create_reservation(1, 101, "2023-03-01", "2023-03-07", 1, &guest1);

    // Print the reservation
    print_reservation(reservation1);

    return 0;
}