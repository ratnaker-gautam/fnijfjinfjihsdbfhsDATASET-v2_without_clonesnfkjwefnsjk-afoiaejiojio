//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME 50

typedef struct {
    int room_number;
    char guest_name[MAX_NAME];
    int is_occupied;
    float price_per_night;
} Room;

Room hotel[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].room_number = i + 1;
        hotel[i].is_occupied = 0;
        hotel[i].price_per_night = (i % 5 + 1) * 50.0; // Pricing strategy
        strcpy(hotel[i].guest_name, ""); // Initialize guest name as empty
    }
}

void display_rooms() {
    printf("\nRoom Number | Guest Name                 | Status       | Price Per Night\n");
    printf("--------------------------------------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%-12d | %-25s | %-12s | $%.2f\n", 
               hotel[i].room_number, 
               hotel[i].is_occupied ? hotel[i].guest_name : "Available", 
               hotel[i].is_occupied ? "Occupied" : "Available", 
               hotel[i].price_per_night);
    }
}

void check_in() {
    int room_number;
    char guest_name[MAX_NAME];
    
    printf("Enter Room Number (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    
    if (room_number < 1 || room_number > MAX_ROOMS || hotel[room_number - 1].is_occupied) {
        printf("Invalid room number or room is already occupied.\n");
        return;
    }

    printf("Enter Guest Name: ");
    scanf(" %[^\n]", guest_name); // Read string with spaces
    hotel[room_number - 1].is_occupied = 1;
    strcpy(hotel[room_number - 1].guest_name, guest_name);
    printf("Checked in %s to room %d.\n", guest_name, room_number);
}

void check_out() {
    int room_number;

    printf("Enter Room Number to Check Out (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    
    if (room_number < 1 || room_number > MAX_ROOMS || !hotel[room_number - 1].is_occupied) {
        printf("Invalid room number or room is already vacant.\n");
        return;
    }

    printf("Checked out %s from room %d.\n", hotel[room_number - 1].guest_name, room_number);
    hotel[room_number - 1].is_occupied = 0;
    strcpy(hotel[room_number - 1].guest_name, ""); // Clear guest name
}

void display_total_income() {
    float total_income = 0.0;
    printf("\nTotal Income from occupied rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].is_occupied) {
            total_income += hotel[i].price_per_night;
        }
    }
    printf("Total Income: $%.2f\n", total_income);
}

void menu() {
    int choice;

    while (1) {
        printf("\nHotel Management System Menu\n");
        printf("1. Display Rooms\n");
        printf("2. Check In\n");
        printf("3. Check Out\n");
        printf("4. Display Total Income\n");
        printf("5. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_rooms();
                break;
            case 2:
                check_in();
                break;
            case 3:
                check_out();
                break;
            case 4:
                display_total_income();
                break;
            case 5:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

int main() {
    initialize_rooms();
    menu();
    return 0;
}