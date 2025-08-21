//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Hotel room structure
typedef struct Room {
    int room_number;
    char room_type[20];
    float price;
    int availability;
} Room;

// Hotel guest structure
typedef struct Guest {
    char name[50];
    char address[100];
    char phone_number[20];
    char email[50];
    int room_number;
    int check_in_date;
    int check_out_date;
} Guest;

// Function to initialize the hotel rooms
void initialize_rooms(Room *rooms, int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        rooms[i].room_number = i + 1;
        strcpy(rooms[i].room_type, "Standard");
        rooms[i].price = 1000.0;
        rooms[i].availability = 1;
    }
}

// Function to display the hotel rooms
void display_rooms(Room *rooms, int num_rooms) {
    printf("\n\t\t\t\t****** Hotel Rooms ******\n\n");
    printf("\t\t\t\t-------------------------------------------------------------------\n");
    printf("\t\t\t\t| Room Number | Room Type | Price | Availability |\n");
    printf("\t\t\t\t-------------------------------------------------------------------\n");
    for (int i = 0; i < num_rooms; i++) {
        printf("\t\t\t\t| %-10d | %-10s | %-5.2f | %-10d |\n", rooms[i].room_number, rooms[i].room_type, rooms[i].price, rooms[i].availability);
    }
    printf("\t\t\t\t-------------------------------------------------------------------\n");
}

// Function to add a new guest
void add_guest(Guest *guests, int *num_guests, Guest new_guest) {
    guests[*num_guests] = new_guest;
    (*num_guests)++;
}

// Function to display the hotel guests
void display_guests(Guest *guests, int num_guests) {
    printf("\n\t\t\t\t****** Hotel Guests ******\n\n");
    printf("\t\t\t\t------------------------------------------------------------------------------------------------------------\n");
    printf("\t\t\t\t| Name | Address | Phone Number | Email | Room Number | Check-In Date | Check-Out Date |\n");
    printf("\t\t\t\t------------------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < num_guests; i++) {
        printf("\t\t\t\t| %-20s | %-20s | %-15s | %-20s | %-10d | %-10d | %-10d |\n", guests[i].name, guests[i].address, guests[i].phone_number, guests[i].email, guests[i].room_number, guests[i].check_in_date, guests[i].check_out_date);
    }
    printf("\t\t\t\t------------------------------------------------------------------------------------------------------------\n");
}

// Main function
int main() {
    // Initialize the hotel rooms
    Room rooms[10];
    initialize_rooms(rooms, 10);

    // Display the hotel rooms
    display_rooms(rooms, 10);

    // Initialize the hotel guests
    Guest guests[10];
    int num_guests = 0;

    // Add a new guest
    Guest new_guest;
    strcpy(new_guest.name, "John Doe");
    strcpy(new_guest.address, "123 Main Street");
    strcpy(new_guest.phone_number, "555-123-4567");
    strcpy(new_guest.email, "johndoe@email.com");
    new_guest.room_number = 1;
    new_guest.check_in_date = 20230301;
    new_guest.check_out_date = 20230307;
    add_guest(guests, &num_guests, new_guest);

    // Display the hotel guests
    display_guests(guests, num_guests);

    return 0;
}