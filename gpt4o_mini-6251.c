//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LEN 50

typedef struct {
    int room_number;
    char customer_name[NAME_LEN];
    int nights;
    float price_per_night;
    int is_occupied;
} Room;

Room hotel[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].room_number = i + 1;
        hotel[i].is_occupied = 0; // Initially all rooms are unoccupied
        hotel[i].price_per_night = 100.0; // Set a default price for each room
    }
}

void display_rooms() {
    printf("\nRoom Number\tCustomer Name\tNights\tPrice per Night\tStatus\n");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].is_occupied) {
            printf("%d\t\t%s\t\t%d\t%.2f\tOccupied\n", hotel[i].room_number, hotel[i].customer_name, hotel[i].nights, hotel[i].price_per_night);
        } else {
            printf("%d\t\t-\t\t-\t-\tAvailable\n", hotel[i].room_number);
        }
    }
}

void check_in() {
    int room_num;
    char name[NAME_LEN];
    int nights;

    printf("Enter room number (1 to %d): ", MAX_ROOMS);
    scanf("%d", &room_num);
    room_num--; // Adjusting for 0-indexing

    if (room_num < 0 || room_num >= MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel[room_num].is_occupied) {
        printf("Room %d is already occupied!\n", room_num + 1);
        return;
    }

    printf("Enter customer name: ");
    scanf(" %[^\n]s", name);
    printf("Enter number of nights: ");
    scanf("%d", &nights);

    hotel[room_num].is_occupied = 1;
    strcpy(hotel[room_num].customer_name, name);
    hotel[room_num].nights = nights;

    printf("Check-in successful! Room %d is now occupied by %s for %d nights.\n", room_num + 1, hotel[room_num].customer_name, nights);
}

void check_out() {
    int room_num;

    printf("Enter room number for check-out (1 to %d): ", MAX_ROOMS);
    scanf("%d", &room_num);
    room_num--; // Adjusting for 0-indexing

    if (room_num < 0 || room_num >= MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotel[room_num].is_occupied) {
        printf("Room %d is not currently occupied!\n", room_num + 1);
        return;
    }

    float total_cost = hotel[room_num].nights * hotel[room_num].price_per_night;
    printf("Total cost for Room %d (Customer: %s) for %d nights: $%.2f\n", room_num + 1, hotel[room_num].customer_name, hotel[room_num].nights, total_cost);

    hotel[room_num].is_occupied = 0; // Marking the room as unoccupied
    printf("Check-out successful! Room %d is now available.\n", room_num + 1);
}

void display_menu() {
    printf("\nHotel Management System\n");
    printf("1. Display Rooms\n");
    printf("2. Check In\n");
    printf("3. Check Out\n");
    printf("4. Exit\n");
}

int main() {
    int choice;

    initialize_rooms();

    while (1) {
        display_menu();
        printf("Enter your choice: ");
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
                printf("Exiting the program. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}