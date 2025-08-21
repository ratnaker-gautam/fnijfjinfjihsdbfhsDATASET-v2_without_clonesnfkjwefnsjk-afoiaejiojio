//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 1000
#define MAX_BOOKINGS 10000

typedef struct {
    int roomNumber;
    int guestID;
    char checkInDate[11];
    char checkOutDate[11];
} Booking;

typedef struct {
    char name[50];
    int age;
    int ID;
} Guest;

typedef struct {
    int roomNumber;
    int pricePerNight;
    char roomType[20];
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    Guest guests[MAX_GUESTS];
    Booking bookings[MAX_BOOKINGS];
    int numOfRooms;
    int numOfGuests;
    int numOfBookings;
} Hotel;

void initializeHotel(Hotel* hotel) {
    hotel->numOfRooms = 0;
    hotel->numOfGuests = 0;
    hotel->numOfBookings = 0;
}

void addRoom(Hotel* hotel, Room room) {
    if (hotel->numOfRooms >= MAX_ROOMS) {
        printf("Error: Maximum number of rooms reached.\n");
        return;
    }
    hotel->rooms[hotel->numOfRooms] = room;
    hotel->numOfRooms++;
}

void addGuest(Hotel* hotel, Guest guest) {
    if (hotel->numOfGuests >= MAX_GUESTS) {
        printf("Error: Maximum number of guests reached.\n");
        return;
    }
    hotel->guests[hotel->numOfGuests] = guest;
    hotel->numOfGuests++;
}

void addBooking(Hotel* hotel, Booking booking) {
    if (hotel->numOfBookings >= MAX_BOOKINGS) {
        printf("Error: Maximum number of bookings reached.\n");
        return;
    }
    hotel->bookings[hotel->numOfBookings] = booking;
    hotel->numOfBookings++;
}

int main() {
    Hotel hotel;
    initializeHotel(&hotel);

    addRoom(&hotel, (Room){1, 100, "Standard"});
    addRoom(&hotel, (Room){2, 200, "Deluxe"});

    addGuest(&hotel, (Guest){"John Doe", 25, 1});
    addGuest(&hotel, (Guest){"Jane Smith", 30, 2});

    addBooking(&hotel, (Booking){1, 1, "2022-01-01", "2022-01-05"});
    addBooking(&hotel, (Booking){2, 2, "2022-01-02", "2022-01-07"});

    return 0;
}