//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
} guest_info;

typedef struct {
    int room_number;
    char room_type;
    int num_adults;
    int num_children;
    float price;
    guest_info guest;
} room_info;

int main() {
    // Create an array of 10 rooms
    room_info rooms[10];

    // Initialize the rooms
    for (int i = 0; i < 10; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].room_type = 'S';
        rooms[i].num_adults = 2;
        rooms[i].num_children = 0;
        rooms[i].price = 100.00;
        strcpy(rooms[i].guest.name, "Guest Name");
        strcpy(rooms[i].guest.address, "Guest Address");
        strcpy(rooms[i].guest.phone, "Guest Phone");
        strcpy(rooms[i].guest.email, "Guest Email");
    }

    // Main loop
    while (1) {
        // Display the menu
        printf("\n\nHotel Management System\n");
        printf("-------------------------\n");
        printf("1. Check in\n");
        printf("2. Check out\n");
        printf("3. Display rooms\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        // Get the user's choice
        int choice;
        scanf("%d", &choice);

        // Process the user's choice
        switch (choice) {
            case 1:
                // Check in a guest
                check_in(rooms);
                break;
            case 2:
                // Check out a guest
                check_out(rooms);
                break;
            case 3:
                // Display the rooms
                display_rooms(rooms);
                break;
            case 4:
                // Exit the program
                exit(0);
            default:
                // Invalid choice
                printf("Invalid choice. Please enter a number between 1 and 4.\n");
        }
    }

    return 0;
}

void check_in(room_info rooms[]) {
    // Get the guest's information
    guest_info guest;
    printf("Enter the guest's name: ");
    scanf("%s", guest.name);
    printf("Enter the guest's address: ");
    scanf("%s", guest.address);
    printf("Enter the guest's phone number: ");
    scanf("%s", guest.phone);
    printf("Enter the guest's email address: ");
    scanf("%s", guest.email);

    // Get the room number
    int room_number;
    printf("Enter the room number: ");
    scanf("%d", &room_number);

    // Check if the room is available
    if (rooms[room_number - 1].room_type == 'S') {
        // The room is available
        // Update the room information
        rooms[room_number - 1].guest = guest;
        rooms[room_number - 1].room_type = 'O';
        // Calculate the price
        rooms[room_number - 1].price = 100.00 * rooms[room_number - 1].num_adults + 50.00 * rooms[room_number - 1].num_children;

        // Print the receipt
        printf("\n\nReceipt\n");
        printf("-------------------------\n");
        printf("Guest name: %s\n", guest.name);
        printf("Room number: %d\n", room_number);
        printf("Room type: %c\n", rooms[room_number - 1].room_type);
        printf("Number of adults: %d\n", rooms[room_number - 1].num_adults);
        printf("Number of children: %d\n", rooms[room_number - 1].num_children);
        printf("Price: $%.2f\n", rooms[room_number - 1].price);
    } else {
        // The room is not available
        printf("Sorry, the room is not available.\n");
    }
}

void check_out(room_info rooms[]) {
    // Get the room number
    int room_number;
    printf("Enter the room number: ");
    scanf("%d", &room_number);

    // Check if the room is occupied
    if (rooms[room_number - 1].room_type == 'O') {
        // The room is occupied
        // Update the room information
        rooms[room_number - 1].room_type = 'S';
        // Print the receipt
        printf("\n\nReceipt\n");
        printf("-------------------------\n");
        printf("Guest name: %s\n", rooms[room_number - 1].guest.name);
        printf("Room number: %d\n", room_number);
        printf("Room type: %c\n", rooms[room_number - 1].room_type);
        printf("Number of adults: %d\n", rooms[room_number - 1].num_adults);
        printf("Number of children: %d\n", rooms[room_number - 1].num_children);
        printf("Price: $%.2f\n", rooms[room_number - 1].price);
    } else {
        // The room is not occupied
        printf("Sorry, the room is not occupied.\n");
    }
}

void display_rooms(room_info rooms[]) {
    // Print the room information
    printf("\n\nRoom Information\n");
    printf("-------------------------\n");
    printf("Room Number | Room Type | Number of Adults | Number of Children | Price\n");
    for (int i = 0; i < 10; i++) {
        printf("%d           | %c          | %d               | %d               | $%.2f\n", rooms[i].room_number, rooms[i].room_type, rooms[i].num_adults, rooms[i].num_children, rooms[i].price);
    }
}