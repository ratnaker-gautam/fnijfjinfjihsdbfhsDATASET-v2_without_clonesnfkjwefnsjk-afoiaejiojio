//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int room_number;
    int is_booked;
    char customer_name[MAX_NAME_LENGTH];
} Room;

Room hotel[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].room_number = i + 1;
        hotel[i].is_booked = 0;
        memset(hotel[i].customer_name, 0, sizeof(hotel[i].customer_name));
    }
}

void book_room() {
    int room_number;
    char customer_name[MAX_NAME_LENGTH];

    printf("Enter room number to book (1 to %d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel[room_number - 1].is_booked) {
        printf("Room %d is already booked!\n", room_number);
    } else {
        printf("Enter customer name: ");
        scanf(" %[^\n]s", customer_name);
        
        hotel[room_number - 1].is_booked = 1;
        strncpy(hotel[room_number - 1].customer_name, customer_name, MAX_NAME_LENGTH);
        printf("Room %d booked successfully for %s.\n", room_number, customer_name);
    }
}

void view_bookings() {
    printf("\nRoom Number\tCustomer Name\n");
    printf("-------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].is_booked) {
            printf("%d\t\t%s\n", hotel[i].room_number, hotel[i].customer_name);
        }
    }
}

void available_rooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotel[i].is_booked) {
            printf("Room %d is available.\n", hotel[i].room_number);
        }
    }
}

void main_menu() {
    while (1) {
        printf("\n---------- Hotel Management System ----------\n");
        printf("1. Book Room\n");
        printf("2. View Bookings\n");
        printf("3. Available Rooms\n");
        printf("4. Exit\n");
        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                book_room();
                break;
            case 2:
                view_bookings();
                break;
            case 3:
                available_rooms();
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

int main() {
    initialize_rooms();
    main_menu();
    return 0;
}