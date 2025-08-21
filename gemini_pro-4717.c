//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store guest information
typedef struct guest {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    int room_number;
    int days_stayed;
    float bill_amount;
} guest;

// Structure to store hotel information
typedef struct hotel {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    int num_rooms;
    int num_occupied_rooms;
    guest guests[100];
} hotel;

// Function to create a new guest
guest create_guest(char *name, char *address, char *phone, char *email, int room_number, int days_stayed, float bill_amount) {
    guest new_guest;
    strcpy(new_guest.name, name);
    strcpy(new_guest.address, address);
    strcpy(new_guest.phone, phone);
    strcpy(new_guest.email, email);
    new_guest.room_number = room_number;
    new_guest.days_stayed = days_stayed;
    new_guest.bill_amount = bill_amount;
    return new_guest;
}

// Function to add a guest to the hotel
void add_guest(hotel *hotel, guest new_guest) {
    hotel->guests[hotel->num_occupied_rooms] = new_guest;
    hotel->num_occupied_rooms++;
}

// Function to find a guest by room number
guest *find_guest_by_room_number(hotel *hotel, int room_number) {
    for (int i = 0; i < hotel->num_occupied_rooms; i++) {
        if (hotel->guests[i].room_number == room_number) {
            return &hotel->guests[i];
        }
    }
    return NULL;
}

// Function to check in a guest
void check_in_guest(hotel *hotel, char *name, char *address, char *phone, char *email, int room_number, int days_stayed, float bill_amount) {
    guest new_guest = create_guest(name, address, phone, email, room_number, days_stayed, bill_amount);
    add_guest(hotel, new_guest);
}

// Function to check out a guest
void check_out_guest(hotel *hotel, int room_number) {
    guest *guest_to_remove = find_guest_by_room_number(hotel, room_number);
    if (guest_to_remove != NULL) {
        for (int i = guest_to_remove - hotel->guests; i < hotel->num_occupied_rooms - 1; i++) {
            hotel->guests[i] = hotel->guests[i + 1];
        }
        hotel->num_occupied_rooms--;
    }
}

// Function to print the guest information
void print_guest_info(guest guest) {
    printf("Name: %s\n", guest.name);
    printf("Address: %s\n", guest.address);
    printf("Phone: %s\n", guest.phone);
    printf("Email: %s\n", guest.email);
    printf("Room Number: %d\n", guest.room_number);
    printf("Days Stayed: %d\n", guest.days_stayed);
    printf("Bill Amount: %.2f\n", guest.bill_amount);
}

// Function to print the hotel information
void print_hotel_info(hotel hotel) {
    printf("Name: %s\n", hotel.name);
    printf("Address: %s\n", hotel.address);
    printf("Phone: %s\n", hotel.phone);
    printf("Email: %s\n", hotel.email);
    printf("Number of Rooms: %d\n", hotel.num_rooms);
    printf("Number of Occupied Rooms: %d\n", hotel.num_occupied_rooms);
}

int main() {
    // Create a new hotel
    hotel hotel1 = {"Hotel 1", "123 Main Street", "555-1212", "hotel1@email.com", 100, 0, {}};

    // Check in a guest
    check_in_guest(&hotel1, "John Smith", "123 Elm Street", "555-1213", "john.smith@email.com", 101, 3, 200.00);

    // Check out a guest
    check_out_guest(&hotel1, 101);

    // Print the guest information
    guest guest1 = {"John Smith", "123 Elm Street", "555-1213", "john.smith@email.com", 101, 3, 200.00};
    print_guest_info(guest1);

    // Print the hotel information
    print_hotel_info(hotel1);

    return 0;
}