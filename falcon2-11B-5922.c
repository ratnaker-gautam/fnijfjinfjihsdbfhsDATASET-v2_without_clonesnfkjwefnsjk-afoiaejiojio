//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char name[50];
    char room_type[10];
    int check_in_date;
    int check_out_date;
    int price;
} Guest;

typedef struct {
    char name[50];
    int check_in_date;
    int check_out_date;
} Reservation;

int main() {
    srand(time(NULL));

    Guest guest1;
    strcpy(guest1.name, "John Doe");
    strcpy(guest1.room_type, "Standard");
    guest1.check_in_date = rand() % 31 + 1;
    guest1.check_out_date = guest1.check_in_date + rand() % 7 + 1;
    guest1.price = (guest1.check_out_date - guest1.check_in_date) * 100;

    Guest guest2;
    strcpy(guest2.name, "Jane Smith");
    strcpy(guest2.room_type, "Deluxe");
    guest2.check_in_date = rand() % 31 + 1;
    guest2.check_out_date = guest2.check_in_date + rand() % 7 + 1;
    guest2.price = (guest2.check_out_date - guest1.check_in_date) * 200;

    Reservation reservation1;
    strcpy(reservation1.name, "Reservation 1");
    reservation1.check_in_date = rand() % 31 + 1;
    reservation1.check_out_date = reservation1.check_in_date + rand() % 7 + 1;

    Reservation reservation2;
    strcpy(reservation2.name, "Reservation 2");
    reservation2.check_in_date = rand() % 31 + 1;
    reservation2.check_out_date = reservation2.check_in_date + rand() % 7 + 1;

    printf("Guest 1:\n");
    printf("Name: %s\n", guest1.name);
    printf("Room Type: %s\n", guest1.room_type);
    printf("Check-in Date: %d\n", guest1.check_in_date);
    printf("Check-out Date: %d\n", guest1.check_out_date);
    printf("Price: %d\n", guest1.price);

    printf("Guest 2:\n");
    printf("Name: %s\n", guest2.name);
    printf("Room Type: %s\n", guest2.room_type);
    printf("Check-in Date: %d\n", guest2.check_in_date);
    printf("Check-out Date: %d\n", guest2.check_out_date);
    printf("Price: %d\n", guest2.price);

    printf("Reservation 1:\n");
    printf("Name: %s\n", reservation1.name);
    printf("Check-in Date: %d\n", reservation1.check_in_date);
    printf("Check-out Date: %d\n", reservation1.check_out_date);

    printf("Reservation 2:\n");
    printf("Name: %s\n", reservation2.name);
    printf("Check-in Date: %d\n", reservation2.check_in_date);
    printf("Check-out Date: %d\n", reservation2.check_out_date);

    return 0;
}