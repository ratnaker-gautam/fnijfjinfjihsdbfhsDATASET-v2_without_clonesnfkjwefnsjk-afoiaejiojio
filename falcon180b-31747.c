//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100
#define MAX_BOOKINGS 1000

typedef struct {
    int room_no;
    char guest_name[50];
    int check_in_date;
    int check_out_date;
    int booking_status;
} Booking;

void initialize_bookings(Booking* bookings) {
    for (int i = 0; i < MAX_BOOKINGS; i++) {
        bookings[i].room_no = -1;
        strcpy(bookings[i].guest_name, "");
        bookings[i].check_in_date = 0;
        bookings[i].check_out_date = 0;
        bookings[i].booking_status = 0;
    }
}

void initialize_rooms(char* rooms[]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i] = (char*)malloc(20 * sizeof(char));
        sprintf(rooms[i], "Room %d", i + 1);
    }
}

int main() {
    Booking bookings[MAX_BOOKINGS];
    initialize_bookings(bookings);

    char* rooms[MAX_ROOMS];
    initialize_rooms(rooms);

    int choice;
    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Make a booking\n");
        printf("2. View bookings\n");
        printf("3. Check-in\n");
        printf("4. Check-out\n");
        printf("5. View available rooms\n");
        printf("6. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            // Make a booking
            break;
        case 2:
            // View bookings
            break;
        case 3:
            // Check-in
            break;
        case 4:
            // Check-out
            break;
        case 5:
            // View available rooms
            break;
        case 6:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}