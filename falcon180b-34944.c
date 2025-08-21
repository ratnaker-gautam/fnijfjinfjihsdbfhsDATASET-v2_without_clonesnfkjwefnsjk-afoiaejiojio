//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 1000
#define MAX_BOOKINGS 10000

typedef struct {
    int room_number;
    char guest_name[50];
    int booking_id;
} Booking;

Booking bookings[MAX_BOOKINGS];
int num_bookings = 0;

void add_booking(int room_number, char guest_name[50], int booking_id) {
    bookings[num_bookings].room_number = room_number;
    strcpy(bookings[num_bookings].guest_name, guest_name);
    bookings[num_bookings].booking_id = booking_id;
    num_bookings++;
}

void display_bookings() {
    printf("Booking Details:\n");
    for (int i = 0; i < num_bookings; i++) {
        printf("Room Number: %d\nGuest Name: %s\nBooking ID: %d\n\n", bookings[i].room_number, bookings[i].guest_name, bookings[i].booking_id);
    }
}

int main() {
    int choice;

    while (1) {
        printf("Hotel Management System\n");
        printf("1. Add Booking\n2. Display Bookings\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            int room_number;
            char guest_name[50];
            int booking_id;

            printf("Enter Room Number: ");
            scanf("%d", &room_number);

            printf("Enter Guest Name: ");
            scanf("%s", guest_name);

            printf("Enter Booking ID: ");
            scanf("%d", &booking_id);

            add_booking(room_number, guest_name, booking_id);
            printf("Booking added successfully!\n");
            break;

        case 2:
            display_bookings();
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}