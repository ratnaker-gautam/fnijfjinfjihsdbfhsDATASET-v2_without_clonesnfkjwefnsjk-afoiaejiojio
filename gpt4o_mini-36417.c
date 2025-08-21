//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int room_number;
    int is_available;
    char customer_name[NAME_LENGTH];
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for(int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].is_available = 1; // All rooms are available initially
        strcpy(rooms[i].customer_name, "");
    }
}

void display_rooms() {
    printf("\nRoom Status:\n");
    printf("Room No.\tStatus\t\tGuest Name\n");
    for(int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t%s\n", 
               rooms[i].room_number, 
               rooms[i].is_available ? "Available" : "Occupied", 
               rooms[i].is_available ? "N/A" : rooms[i].customer_name);
    }
}

void book_room() {
    int room_number;
    char customer_name[NAME_LENGTH];

    printf("Enter room number (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    if(room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if(!rooms[room_number - 1].is_available) {
        printf("Room %d is already occupied!\n", room_number);
        return;
    }

    printf("Enter guest name: ");
    scanf(" %[^\n]", customer_name); // allow spaces in name
    rooms[room_number - 1].is_available = 0;
    strcpy(rooms[room_number - 1].customer_name, customer_name);
    printf("Room %d booked successfully for %s!\n", room_number, customer_name);
}

void checkout_room() {
    int room_number;

    printf("Enter room number for checkout (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    if(room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if(rooms[room_number - 1].is_available) {
        printf("Room %d is already available!\n", room_number);
        return;
    }

    rooms[room_number - 1].is_available = 1;
    strcpy(rooms[room_number - 1].customer_name, "");
    printf("Room %d checked out successfully!\n", room_number);
}

int main() {
    int choice;

    initialize_rooms();

    do {
        printf("\n=== Hotel Management System ===\n");
        printf("1. Display Rooms\n");
        printf("2. Book Room\n");
        printf("3. Checkout Room\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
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
                printf("Exiting the system. Have a great day!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice != 4);

    return 0;
}