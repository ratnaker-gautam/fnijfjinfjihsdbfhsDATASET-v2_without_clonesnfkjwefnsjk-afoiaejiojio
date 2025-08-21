//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100
#define MAX_BOOKINGS 100

typedef struct {
    int room_number;
    char guest_name[50];
    int booking_id;
} Booking;

typedef struct {
    int room_number;
    int is_available;
} Room;

int main() {
    Room rooms[MAX_ROOMS]; // Array to store room information
    Booking bookings[MAX_BOOKINGS]; // Array to store booking information
    int num_rooms = 0, num_guests = 0, num_bookings = 0;

    // Initialize all rooms as available
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].is_available = 1;
    }

    int choice = 0;
    while (choice!= 5) {
        printf("\nHOTEL MANAGEMENT SYSTEM\n");
        printf("1. Add Room\n2. Remove Room\n3. Add Booking\n4. Remove Booking\n5. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter new room number: ");
                scanf("%d", &rooms[num_rooms].room_number);
                num_rooms++;
                printf("Room added successfully!\n");
                break;
            case 2:
                printf("Enter room number to remove: ");
                scanf("%d", &rooms[num_rooms - 1].room_number);
                rooms[num_rooms - 1].is_available = 1;
                num_rooms--;
                printf("Room removed successfully!\n");
                break;
            case 3:
                printf("Enter guest name: ");
                scanf("%s", bookings[num_bookings].guest_name);
                printf("Enter room number: ");
                scanf("%d", &bookings[num_bookings].room_number);
                printf("Enter booking ID: ");
                scanf("%d", &bookings[num_bookings].booking_id);
                num_bookings++;
                printf("Booking added successfully!\n");
                break;
            case 4:
                printf("Enter booking ID to remove: ");
                scanf("%d", &bookings[num_bookings - 1].booking_id);
                bookings[num_bookings - 1].room_number = 0;
                num_bookings--;
                printf("Booking removed successfully!\n");
                break;
            case 5:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}