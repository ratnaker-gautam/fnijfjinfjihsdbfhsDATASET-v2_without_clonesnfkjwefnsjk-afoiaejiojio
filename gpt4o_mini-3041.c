//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ROOMS 50
#define NAME_LEN 100

typedef struct {
    int room_number;
    int is_available;
    char guest_name[NAME_LEN];
} Room;

Room hotel[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].room_number = i + 1;
        hotel[i].is_available = 1; // All rooms are available at the start
        strcpy(hotel[i].guest_name, "");
    }
}

void display_rooms(int index) {
    if (index >= MAX_ROOMS) {
        return; // Base case
    }
    
    if (hotel[index].is_available) {
        printf("Room %d: Available\n", hotel[index].room_number);
    } else {
        printf("Room %d: Booked by %s\n", hotel[index].room_number, hotel[index].guest_name);
    }
    
    display_rooms(index + 1); // Recursive call to display next room
}

void book_room(int room_number, char *guest_name, int index) {
    if (index >= MAX_ROOMS) {
        printf("Room not found!\n");
        return; // Base case: room not found
    }
    
    if (hotel[index].room_number == room_number) {
        if (hotel[index].is_available) {
            hotel[index].is_available = 0; // Book the room
            strcpy(hotel[index].guest_name, guest_name);
            printf("Room %d has been successfully booked by %s.\n", room_number, guest_name);
        } else {
            printf("Room %d is already booked by %s.\n", room_number, hotel[index].guest_name);
        }
        return; // Room found and processed
    }
    
    book_room(room_number, guest_name, index + 1); // Recursive call to search for room in next index
}

void cancel_booking(int room_number, int index) {
    if (index >= MAX_ROOMS) {
        printf("Room not found!\n");
        return; // Base case
    }
    
    if (hotel[index].room_number == room_number) {
        if (!hotel[index].is_available) {
            hotel[index].is_available = 1; // Cancel the booking
            strcpy(hotel[index].guest_name, "");
            printf("Room %d booking has been cancelled.\n", room_number);
        } else {
            printf("Room %d is not booked.\n", room_number);
        }
        return; // Room found and processed
    }
    
    cancel_booking(room_number, index + 1); // Recursive call to cancel booking in next index
}

void menu() {
    printf("\nHotel Management System\n");
    printf("1. Display Available Rooms\n");
    printf("2. Book a Room\n");
    printf("3. Cancel a Booking\n");
    printf("4. Exit\n");
}

int main() {
    initialize_rooms();
    int choice;
    
    while (1) {
        menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if (choice == 1) {
            display_rooms(0); // Start displaying from first room
        } else if (choice == 2) {
            int room_number;
            char guest_name[NAME_LEN];
            printf("Enter room number to book: ");
            scanf("%d", &room_number);
            printf("Enter guest name: ");
            scanf(" %[^\n]", guest_name); // To read string with spaces
            book_room(room_number, guest_name, 0); // Start booking from first room
        } else if (choice == 3) {
            int room_number;
            printf("Enter room number to cancel: ");
            scanf("%d", &room_number);
            cancel_booking(room_number, 0); // Start cancel booking from first room
        } else if (choice == 4) {
            printf("Exiting the Hotel Management System. Goodbye!\n");
            break; // Exit the loop
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}