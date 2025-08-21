//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a room
typedef struct Room {
    int room_no;
    char room_type;
    int available;
    int price;
} Room;

// Define the structure of a guest
typedef struct Guest {
    char name[20];
    int room_no;
    int days;
    float total_amount;
} Guest;

// Create an array of rooms
Room rooms[10] = {
    {1, 'A', 1, 1000},
    {2, 'B', 0, 1200},
    {3, 'A', 1, 1000},
    {4, 'B', 0, 1200},
    {5, 'A', 1, 1000},
    {6, 'B', 0, 1200},
    {7, 'A', 1, 1000},
    {8, 'B', 0, 1200},
    {9, 'A', 1, 1000},
    {10, 'B', 0, 1200}
};

// Create an array of guests
Guest guests[10] = {
    {"John Doe", 1, 3, 3000},
    {"Jane Doe", 2, 2, 2400},
    {"Peter Pan", 3, 1, 1500},
    {"Mary Poppins", 4, 2, 2400},
    {"The Wizard of Oz", 5, 3, 3000},
    {"The Little Mermaid", 6, 2, 2400},
    {"Aladdin", 7, 1, 1500},
    {"Snow White", 8, 2, 2400},
    {"Sleeping Beauty", 9, 3, 3000},
    {"Cinderella", 10, 2, 2400}
};

// Function to check if a room is available
int is_room_available(int room_no) {
    for (int i = 0; i < 10; i++) {
        if (rooms[i].room_no == room_no && rooms[i].available) {
            return 1;
        }
    }
    return 0;
}

// Function to calculate the total amount for a guest
float calculate_total_amount(int days, int price) {
    return days * price;
}

// Function to check if a guest is eligible for a discount
int is_guest_eligible_for_discount(char name) {
    for (int i = 0; i < 10; i++) {
        if (guests[i].name == name) {
            return 1;
        }
    }
    return 0;
}

// Function to generate a receipt
void generate_receipt(Guest guest) {
    printf("------------------------------------------------------------------------\n");
    printf("Hotel Management System\n");
    printf("------------------------------------------------------------------------\n");
    printf("Name: %s\n", guest.name);
    printf("Room No: %d\n", guest.room_no);
    printf("Days: %d\n", guest.days);
    printf("Total Amount: %.2f\n", guest.total_amount);
    printf("------------------------------------------------------------------------\n");
}

int main() {
    // Check if a room is available
    if (is_room_available(2)) {
        // Calculate the total amount for a guest
        float total_amount = calculate_total_amount(3, 1200);

        // Check if the guest is eligible for a discount
        if (is_guest_eligible_for_discount("Jane Doe")) {
            // Generate a receipt
            generate_receipt(guests[1]);
        } else {
            printf("Sorry, you are not eligible for a discount.\n");
        }
    } else {
        printf("Sorry, the room is not available.\n");
    }

    return 0;
}