//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Booking {
    int bookingId;
    char *guestName;
    int roomNumber;
    int checkInDate;
    int checkOutDate;
    float amountPaid;
} Booking;

typedef struct Hotel {
    char *hotelName;
    int numRooms;
    Booking *bookings;
} Hotel;

// Function to create a new booking
Booking *createBooking(int id, char *name, int roomNum, int checkIn, int checkOut, float amount) {
    Booking *booking = (Booking *)malloc(sizeof(Booking));
    booking->bookingId = id;
    booking->guestName = name;
    booking->roomNumber = roomNum;
    booking->checkInDate = checkIn;
    booking->checkOutDate = checkOut;
    booking->amountPaid = amount;
    return booking;
}

// Function to add a booking to a hotel
void addBooking(Hotel *hotel, Booking *booking) {
    hotel->bookings = (Booking *)realloc(hotel->bookings, (hotel->numRooms + 1) * sizeof(Booking));
    hotel->bookings[hotel->numRooms++] = *booking;
}

// Function to get the total revenue from a hotel
float getRevenue(Hotel *hotel) {
    float revenue = 0;
    for (int i = 0; i < hotel->numRooms; i++) {
        revenue += hotel->bookings[i].amountPaid;
    }
    return revenue;
}

// Function to print the details of a booking
void printBooking(Booking *booking) {
    printf("Booking ID: %d\n", booking->bookingId);
    printf("Guest Name: %s\n", booking->guestName);
    printf("Room Number: %d\n", booking->roomNumber);
    printf("Check In Date: %d\n", booking->checkInDate);
    printf("Check Out Date: %d\n", booking->checkOutDate);
    printf("Amount Paid: %.2f\n", booking->amountPaid);
}

// Function to print the details of a hotel
void printHotel(Hotel *hotel) {
    printf("Hotel Name: %s\n", hotel->hotelName);
    printf("Number of Rooms: %d\n", hotel->numRooms);
    for (int i = 0; i < hotel->numRooms; i++) {
        printBooking(&hotel->bookings[i]);
    }
}

int main() {
    // Create a new hotel
    Hotel *hotel = (Hotel *)malloc(sizeof(Hotel));
    hotel->hotelName = "The Grand Hotel";
    hotel->numRooms = 0;
    hotel->bookings = NULL;

    // Add some bookings to the hotel
    Booking *booking1 = createBooking(1, "John Doe", 101, 20230301, 20230303, 100.00);
    addBooking(hotel, booking1);
    Booking *booking2 = createBooking(2, "Jane Doe", 102, 20230304, 20230306, 150.00);
    addBooking(hotel, booking2);
    Booking *booking3 = createBooking(3, "John Smith", 103, 20230307, 20230309, 200.00);
    addBooking(hotel, booking3);

    // Print the details of the hotel
    printHotel(hotel);

    // Get the total revenue from the hotel
    float revenue = getRevenue(hotel);
    printf("Total Revenue: %.2f\n", revenue);

    // Free the memory allocated for the hotel and its bookings
    free(hotel->hotelName);
    for (int i = 0; i < hotel->numRooms; i++) {
        free(hotel->bookings[i].guestName);
    }
    free(hotel->bookings);
    free(hotel);

    return 0;
}