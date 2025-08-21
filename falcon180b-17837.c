//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 200
#define MAX_RESERVATIONS 300

typedef struct {
    int room_number;
    char guest_name[50];
    int reservation_date;
    int reservation_duration;
    int status;
} Reservation;

Reservation reservations[MAX_RESERVATIONS];
int num_reservations = 0;

void add_reservation(int room_number, char guest_name[], int reservation_date, int reservation_duration) {
    if (num_reservations >= MAX_RESERVATIONS) {
        printf("All reservations are full.\n");
        return;
    }

    reservations[num_reservations].room_number = room_number;
    strcpy(reservations[num_reservations].guest_name, guest_name);
    reservations[num_reservations].reservation_date = reservation_date;
    reservations[num_reservations].reservation_duration = reservation_duration;
    reservations[num_reservations].status = 1;

    num_reservations++;
}

void cancel_reservation(int reservation_number) {
    if (reservation_number < 0 || reservation_number >= num_reservations) {
        printf("Invalid reservation number.\n");
        return;
    }

    reservations[reservation_number].status = 0;
}

void view_reservations() {
    printf("Reservation List:\n");
    for (int i = 0; i < num_reservations; i++) {
        if (reservations[i].status == 1) {
            printf("%d. Room %d, Guest: %s, Reservation Date: %d, Duration: %d\n", i+1, reservations[i].room_number, reservations[i].guest_name, reservations[i].reservation_date, reservations[i].reservation_duration);
        }
    }
}

void main() {
    int choice;

    do {
        printf("Hotel Management System\n");
        printf("1. Add Reservation\n");
        printf("2. Cancel Reservation\n");
        printf("3. View Reservations\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int room_number, reservation_date, reservation_duration;
                char guest_name[50];
                printf("Enter room number: ");
                scanf("%d", &room_number);
                printf("Enter guest name: ");
                scanf("%s", guest_name);
                printf("Enter reservation date (YYYYMMDD): ");
                scanf("%d", &reservation_date);
                printf("Enter reservation duration (in days): ");
                scanf("%d", &reservation_duration);
                add_reservation(room_number, guest_name, reservation_date, reservation_duration);
                break;

            case 2:
                int reservation_number;
                printf("Enter reservation number to cancel: ");
                scanf("%d", &reservation_number);
                cancel_reservation(reservation_number);
                break;

            case 3:
                view_reservations();
                break;

            case 4:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice!= 4);
}