//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_NAME_LENGTH 100

typedef struct {
    int room_number;
    char guest_name[MAX_NAME_LENGTH];
    int nights;
    float price_per_night;
    int is_booked;
} Room;

Room hotel[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].room_number = i + 1;
        hotel[i].is_booked = 0; // all rooms are available at the start
    }
}

void display_available_rooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].is_booked == 0) {
            printf("Room %d: Price per night: $%.2f\n", hotel[i].room_number, hotel[i].price_per_night);
        }
    }
}

void book_room() {
    int room_number;
    char guest_name[MAX_NAME_LENGTH];
    int nights;

    printf("Enter room number to book: ");
    scanf("%d", &room_number);

    if (room_number < 1 || room_number > MAX_ROOMS || hotel[room_number - 1].is_booked) {
        printf("Room is not available or invalid.\n");
        return;
    }

    printf("Enter guest name: ");
    scanf(" %[^\n]", guest_name);
    printf("Enter number of nights: ");
    scanf("%d", &nights);

    hotel[room_number - 1].is_booked = 1;
    strcpy(hotel[room_number - 1].guest_name, guest_name);
    hotel[room_number - 1].nights = nights;
    hotel[room_number - 1].price_per_night = 100.00; // Example fixed price
    printf("Room %d booked successfully for %d nights.\n", room_number, nights);
}

void checkout_room() {
    int room_number;

    printf("Enter room number to checkout: ");
    scanf("%d", &room_number);

    if (room_number < 1 || room_number > MAX_ROOMS || !hotel[room_number - 1].is_booked) {
        printf("Room is not booked or invalid.\n");
        return;
    }

    float total_amount = hotel[room_number - 1].price_per_night * hotel[room_number - 1].nights;
    printf("Checkout successful for %s from Room %d. Total amount: $%.2f\n",
           hotel[room_number - 1].guest_name, room_number, total_amount);
    
    hotel[room_number - 1].is_booked = 0; // Mark room as available
    memset(hotel[room_number - 1].guest_name, 0, MAX_NAME_LENGTH); // Clear guest name
}

void display_room_status() {
    printf("Room Status:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].is_booked) {
            printf("Room %d: Booked by %s for %d nights at $%.2f/night\n",
                   hotel[i].room_number, hotel[i].guest_name, hotel[i].nights, hotel[i].price_per_night);
        } else {
            printf("Room %d: Available\n", hotel[i].room_number);
        }
    }
}

int main() {
    initialize_rooms();
    int choice;

    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Checkout a Room\n");
        printf("4. Display Room Status\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_available_rooms();
                break;
            case 2:
                book_room();
                break;
            case 3:
                checkout_room();
                break;
            case 4:
                display_room_status();
                break;
            case 5:
                printf("Exiting the program...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}