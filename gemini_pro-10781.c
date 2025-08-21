//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store hotel room details
typedef struct room {
    int room_number;
    int occupancy;
    float price;
    char type[20];
} room;

// Structure to store guest details
typedef struct guest {
    int guest_id;
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
} guest;

// Function to initialize the hotel rooms
void initialize_rooms(room rooms[], int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].occupancy = 0;
        rooms[i].price = 100.00;
        strcpy(rooms[i].type, "Standard");
    }
}

// Function to display the hotel rooms
void display_rooms(room rooms[], int num_rooms) {
    printf("Hotel Rooms:\n");
    printf("----------------------------------------------------------------------------------\n");
    printf("| Room Number | Occupancy | Price | Type |\n");
    printf("----------------------------------------------------------------------------------\n");
    for (int i = 0; i < num_rooms; i++) {
        printf("| %-11d | %-9d | %-5.2f | %-10s |\n", rooms[i].room_number, rooms[i].occupancy, rooms[i].price, rooms[i].type);
    }
    printf("----------------------------------------------------------------------------------\n");
}

// Function to add a new guest
void add_guest(guest guests[], int *num_guests) {
    printf("Enter guest details:\n");
    printf("----------------------------------------------------------------------------------\n");
    printf("Guest ID: ");
    scanf("%d", &guests[*num_guests].guest_id);
    printf("Name: ");
    scanf("%s", guests[*num_guests].name);
    printf("Address: ");
    scanf("%s", guests[*num_guests].address);
    printf("Phone: ");
    scanf("%s", guests[*num_guests].phone);
    printf("Email: ");
    scanf("%s", guests[*num_guests].email);
    (*num_guests)++;
}

// Function to search for a guest by ID
int search_guest_by_id(guest guests[], int num_guests, int guest_id) {
    for (int i = 0; i < num_guests; i++) {
        if (guests[i].guest_id == guest_id) {
            return i;
        }
    }
    return -1;
}

// Function to check in a guest
void check_in_guest(room rooms[], guest guests[], int num_rooms, int *num_guests) {
    int guest_id, room_number;
    printf("Enter guest ID: ");
    scanf("%d", &guest_id);
    int guest_index = search_guest_by_id(guests, *num_guests, guest_id);
    if (guest_index == -1) {
        printf("Guest not found.\n");
        return;
    }
    printf("Enter room number: ");
    scanf("%d", &room_number);
    int room_index = room_number - 1;
    if (room_index < 0 || room_index >= num_rooms) {
        printf("Invalid room number.\n");
        return;
    }
    if (rooms[room_index].occupancy == 1) {
        printf("Room is already occupied.\n");
        return;
    }
    rooms[room_index].occupancy = 1;
    printf("Guest checked in successfully.\n");
}

// Function to check out a guest
void check_out_guest(room rooms[], guest guests[], int num_rooms, int *num_guests) {
    int guest_id, room_number;
    printf("Enter guest ID: ");
    scanf("%d", &guest_id);
    int guest_index = search_guest_by_id(guests, *num_guests, guest_id);
    if (guest_index == -1) {
        printf("Guest not found.\n");
        return;
    }
    printf("Enter room number: ");
    scanf("%d", &room_number);
    int room_index = room_number - 1;
    if (room_index < 0 || room_index >= num_rooms) {
        printf("Invalid room number.\n");
        return;
    }
    if (rooms[room_index].occupancy == 0) {
        printf("Room is already empty.\n");
        return;
    }
    rooms[room_index].occupancy = 0;
    printf("Guest checked out successfully.\n");
}

// Function to display the guest list
void display_guests(guest guests[], int num_guests) {
    printf("Guest List:\n");
    printf("----------------------------------------------------------------------------------\n");
    printf("| Guest ID | Name | Address | Phone | Email |\n");
    printf("----------------------------------------------------------------------------------\n");
    for (int i = 0; i < num_guests; i++) {
        printf("| %-9d | %-20s | %-20s | %-15s | %-20s |\n", guests[i].guest_id, guests[i].name, guests[i].address, guests[i].phone, guests[i].email);
    }
    printf("----------------------------------------------------------------------------------\n");
}

// Main function
int main() {
    // Initialize the hotel rooms
    room rooms[10];
    initialize_rooms(rooms, 10);

    // Initialize the guest list
    guest guests[10];
    int num_guests = 0;

    // Display the main menu
    int choice;
    do {
        printf("Hotel Management System\n");
        printf("------------------------\n");
        printf("1. Display Hotel Rooms\n");
        printf("2. Add Guest\n");
        printf("3. Check In Guest\n");
        printf("4. Check Out Guest\n");
        printf("5. Display Guest List\n");
        printf("6. Exit\n");
        printf("------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the selected action
        switch (choice) {
            case 1:
                display_rooms(rooms, 10);
                break;
            case 2:
                add_guest(guests, &num_guests);
                break;
            case 3:
                check_in_guest(rooms, guests, 10, &num_guests);
                break;
            case 4:
                check_out_guest(rooms, guests, 10, &num_guests);
                break;
            case 5:
                display_guests(guests, num_guests);
                break;
            case 6:
                printf("Exiting the system...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}