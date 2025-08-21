//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 30

typedef struct {
    int room_number;
    char customer_name[NAME_LENGTH];
    int is_booked;
} Room;

Room hotel[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].room_number = i + 1;
        hotel[i].is_booked = 0;
        strcpy(hotel[i].customer_name, "No Guest");
    }
}

void display_rooms() {
    printf("\n=========================\n");
    printf("       Room Status      \n");
    printf("=========================\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].is_booked) {
            printf("Room %d : Booked by %s\n", hotel[i].room_number, hotel[i].customer_name);
        } else {
            printf("Room %d : Available\n", hotel[i].room_number);
        }
    }
    printf("=========================\n");
}

void book_room() {
    int room_number;
    char customer[NAME_LENGTH];
    
    printf("Enter room number to book (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    getchar();  // Consume newline character
    if(room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }
    
    if (hotel[room_number - 1].is_booked) {
        printf("Room %d is already booked!\n", room_number);
        return;
    }

    printf("Enter guest name: ");
    fgets(customer, NAME_LENGTH, stdin);
    customer[strcspn(customer, "\n")] = 0;  // Remove newline

    hotel[room_number - 1].is_booked = 1;
    strcpy(hotel[room_number - 1].customer_name, customer);
    printf("Room %d successfully booked for %s!\n", room_number, customer);
}

void checkout_room() {
    int room_number;
    printf("Enter room number to checkout (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    
    if(room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }
    
    if (!hotel[room_number - 1].is_booked) {
        printf("Room %d is already empty!\n", room_number);
        return;
    }

    hotel[room_number - 1].is_booked = 0;
    strcpy(hotel[room_number - 1].customer_name, "No Guest");
    printf("Room %d has been checked out successfully!\n", room_number);
}

void display_menu() {
    printf("\n=========================\n");
    printf("  Hotel Management System\n");
    printf("=========================\n");
    printf("1. Display Rooms\n");
    printf("2. Book Room\n");
    printf("3. Checkout Room\n");
    printf("4. Exit\n");
    printf("=========================\n");
    printf("Select an option: ");
}

int main() {
    int choice;
    
    initialize_rooms();
    
    while (1) {
        display_menu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                display_rooms();
                break;
            case 2:
                book_room();
                break;
            case 3:
                checkout_room();
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
    
    return 0;
}