//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>

// Declare the hotel structure
typedef struct hotel {
    char name[50];
    int num_rooms;
    float price;
    int rating;
} Hotel;

// Declare the guest structure
typedef struct guest {
    char name[50];
    int age;
    char address[100];
    char phone[20];
    char email[50];
} Guest;

// Declare the reservation structure
typedef struct reservation {
    int id;
    Hotel hotel;
    Guest guest;
    char check_in[20];
    char check_out[20];
} Reservation;

// Create a new hotel
Hotel create_hotel(char *name, int num_rooms, float price, int rating) {
    Hotel hotel;
    strcpy(hotel.name, name);
    hotel.num_rooms = num_rooms;
    hotel.price = price;
    hotel.rating = rating;
    return hotel;
}

// Create a new guest
Guest create_guest(char *name, int age, char *address, char *phone, char *email) {
    Guest guest;
    strcpy(guest.name, name);
    guest.age = age;
    strcpy(guest.address, address);
    strcpy(guest.phone, phone);
    strcpy(guest.email, email);
    return guest;
}

// Create a new reservation
Reservation create_reservation(int id, Hotel hotel, Guest guest, char *check_in, char *check_out) {
    Reservation reservation;
    reservation.id = id;
    reservation.hotel = hotel;
    reservation.guest = guest;
    strcpy(reservation.check_in, check_in);
    strcpy(reservation.check_out, check_out);
    return reservation;
}

// Print the hotel details
void print_hotel(Hotel hotel) {
    printf("Name: %s\n", hotel.name);
    printf("Number of rooms: %d\n", hotel.num_rooms);
    printf("Price: %.2f\n", hotel.price);
    printf("Rating: %d\n", hotel.rating);
}

// Print the guest details
void print_guest(Guest guest) {
    printf("Name: %s\n", guest.name);
    printf("Age: %d\n", guest.age);
    printf("Address: %s\n", guest.address);
    printf("Phone: %s\n", guest.phone);
    printf("Email: %s\n", guest.email);
}

// Print the reservation details
void print_reservation(Reservation reservation) {
    printf("ID: %d\n", reservation.id);
    print_hotel(reservation.hotel);
    print_guest(reservation.guest);
    printf("Check in: %s\n", reservation.check_in);
    printf("Check out: %s\n", reservation.check_out);
}

// Main function
int main() {
    // Create a new hotel
    Hotel hotel = create_hotel("Happy Hotel", 100, 100.0, 5);

    // Create a new guest
    Guest guest = create_guest("John Doe", 30, "123 Main Street", "123-456-7890", "john.doe@email.com");

    // Create a new reservation
    Reservation reservation = create_reservation(1, hotel, guest, "2023-01-01", "2023-01-07");

    // Print the reservation details
    print_reservation(reservation);

    return 0;
}