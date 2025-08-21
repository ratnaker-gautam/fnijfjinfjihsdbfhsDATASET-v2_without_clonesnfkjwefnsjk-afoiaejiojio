//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_ROOM_TYPES 5
#define MAX_GUESTS 50
#define MAX_RESERVATIONS 50
#define MAX_STAFF 20

enum RoomType {
    STANDARD,
    DELUXE,
    SUITE,
    PENTHOUSE,
    PRESIDENTIAL_SUITE
};

enum StaffRole {
    RECEPTIONIST,
    HOUSEKEEPER,
    WAITER,
    CHEF,
    MANAGER
};

struct Guest {
    int id;
    char name[50];
    int age;
    char email[100];
    int phone;
};

struct Room {
    int id;
    enum RoomType type;
    int price;
    int status;
};

struct Staff {
    int id;
    enum StaffRole role;
    char name[50];
    int age;
    char email[100];
    int phone;
};

struct Reservation {
    int id;
    struct Guest guest;
    struct Room room;
    int checkInDate;
    int checkOutDate;
    int status;
};

void initialize(struct Room *rooms, struct Staff *staff) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].id = i + 1;
        rooms[i].type = STANDARD;
        rooms[i].price = 100;
        rooms[i].status = 0;
    }

    for (int i = 0; i < MAX_STAFF; i++) {
        staff[i].id = i + 1;
        staff[i].role = RECEPTIONIST;
        strcpy(staff[i].name, "John Doe");
        staff[i].age = 25;
        strcpy(staff[i].email, "johndoe@example.com");
        staff[i].phone = 1234567890;
    }
}

void createReservation(struct Reservation *reservation, int roomId, int guestId) {
    reservation->id = 1;
    reservation->guest.id = guestId;
    reservation->room.id = roomId;
    reservation->checkInDate = 20211001;
    reservation->checkOutDate = 20211005;
    reservation->status = 1;
}

void displayReservation(struct Reservation reservation) {
    printf("Reservation ID: %d\n", reservation.id);
    printf("Guest ID: %d\n", reservation.guest.id);
    printf("Room ID: %d\n", reservation.room.id);
    printf("Check-in Date: %d\n", reservation.checkInDate);
    printf("Check-out Date: %d\n", reservation.checkOutDate);
    printf("Status: %d\n", reservation.status);
}

int main() {
    struct Room rooms[MAX_ROOMS];
    struct Staff staff[MAX_STAFF];
    struct Reservation reservation;

    initialize(rooms, staff);

    createReservation(&reservation, 1, 1);

    displayReservation(reservation);

    return 0;
}