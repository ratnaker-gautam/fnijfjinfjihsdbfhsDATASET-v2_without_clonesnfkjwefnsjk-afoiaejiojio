//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char name[50];
    int age;
    int room_no;
} Guest;

typedef struct {
    Guest guest;
    char comments[100];
} Reservation;

int main() {
    srand(time(NULL));

    // Create a list of guests
    Guest guests[10];

    // Create a list of reservations
    Reservation reservations[10];

    // Fill the list of guests
    for (int i = 0; i < 10; i++) {
        strcpy(guests[i].name, "Guest ");
        guests[i].age = rand() % 50 + 18;
        guests[i].room_no = rand() % 100 + 101;
    }

    // Fill the list of reservations
    for (int i = 0; i < 10; i++) {
        strcpy(reservations[i].comments, "Reservation ");
        reservations[i].guest.age = rand() % 50 + 18;
        reservations[i].guest.room_no = rand() % 100 + 101;
    }

    // Display the guest list
    printf("Guest List:\n");
    for (int i = 0; i < 10; i++) {
        printf("Name: %s, Age: %d, Room No: %d\n", guests[i].name, guests[i].age, guests[i].room_no);
    }

    // Display the reservation list
    printf("Reservation List:\n");
    for (int i = 0; i < 10; i++) {
        printf("Comments: %s, Guest Age: %d, Guest Room No: %d\n", reservations[i].comments, reservations[i].guest.age, reservations[i].guest.room_no);
    }

    return 0;
}