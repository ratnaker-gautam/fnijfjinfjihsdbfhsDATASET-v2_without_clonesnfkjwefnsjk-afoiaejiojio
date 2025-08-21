//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int room_number;
    char guest_name[NAME_LENGTH];
    char check_in_date[11];
    char check_out_date[11];
    int is_occupied;
} Room;

Room hotel[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].room_number = i + 1;
        hotel[i].is_occupied = 0; // Room is not occupied by default
    }
}

void book_room() {
    int room_number;
    printf("Enter room number to book (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);

    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel[room_number - 1].is_occupied) {
        printf("Room %d is already occupied!\n", room_number);
    } else {
        printf("Enter guest name: ");
        scanf("%s", hotel[room_number - 1].guest_name);
        printf("Enter check-in date (YYYY-MM-DD): ");
        scanf("%s", hotel[room_number - 1].check_in_date);
        printf("Enter check-out date (YYYY-MM-DD): ");
        scanf("%s", hotel[room_number - 1].check_out_date);
        
        hotel[room_number - 1].is_occupied = 1;
        printf("Room %d booked successfully!\n", room_number);
    }
}

void check_out() {
    int room_number;
    printf("Enter room number to check out (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    
    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotel[room_number - 1].is_occupied) {
        printf("Room %d is not occupied!\n", room_number);
    } else {
        printf("Checking out room %d...\n", room_number);
        hotel[room_number - 1].is_occupied = 0; // Mark room as not occupied
        memset(hotel[room_number - 1].guest_name, 0, NAME_LENGTH); // Clear name
        memset(hotel[room_number - 1].check_in_date, 0, 11); // Clear check-in date
        memset(hotel[room_number - 1].check_out_date, 0, 11); // Clear check-out date
        printf("Checked out from room %d successfully!\n", room_number);
    }
}

void display_rooms() {
    printf("Room Number | Guest Name         | Check-in Date | Check-out Date | Status\n");
    printf("---------------------------------------------------------------------------\n");
    
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].is_occupied) {
            printf("%-12d | %-18s | %-13s | %-14s | Occupied\n", 
                   hotel[i].room_number, hotel[i].guest_name, 
                   hotel[i].check_in_date, hotel[i].check_out_date);
        } else {
            printf("%-12d | %-18s | %-13s | %-14s | Available\n", 
                   hotel[i].room_number, "N/A", "N/A", "N/A");
        }
    }  
}

int main() {
    int choice;
    initialize_rooms();

    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Book Room\n");
        printf("2. Check Out\n");
        printf("3. Display Rooms\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                book_room();
                break;
            case 2:
                check_out();
                break;
            case 3:
                display_rooms();
                break;
            case 4:
                printf("Exiting the hotel management system.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}