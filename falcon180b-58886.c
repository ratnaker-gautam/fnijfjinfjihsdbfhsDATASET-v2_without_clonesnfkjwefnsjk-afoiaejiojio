//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 1000
#define MAX_BOOKINGS 1000
#define MAX_STAFF 100
#define MAX_AMENITIES 50
#define MAX_ROOM_TYPES 10
#define MAX_CUSTOMER_TYPES 5
#define MAX_ROOM_AMENITIES 10
#define MAX_STAFF_TYPES 5
#define MAX_ROOM_STATUS 5

typedef struct {
    char name[50];
    int age;
    char gender[10];
    char email[50];
    char phone[15];
    int customerType;
} Guest;

typedef struct {
    int staffID;
    char name[50];
    int age;
    char gender[10];
    char email[50];
    char phone[15];
    int staffType;
} Staff;

typedef struct {
    int roomID;
    char roomType[50];
    int roomStatus;
    int basePrice;
    int numGuests;
    int numNights;
    int totalPrice;
} Room;

typedef struct {
    char amenityName[50];
    int amenityType;
    int price;
} Amenity;

typedef struct {
    int bookingID;
    int guestID;
    int roomID;
    int checkInDate;
    int checkOutDate;
    int numNights;
    int totalPrice;
} Booking;

int main() {
    return 0;
}