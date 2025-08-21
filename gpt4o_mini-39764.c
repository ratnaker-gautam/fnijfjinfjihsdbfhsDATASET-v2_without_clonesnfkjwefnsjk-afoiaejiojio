//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKINGS 100

struct Booking {
    int bookingId;
    char guestName[50];
    char roomType[20];
    int days;
};

struct Hotel {
    char name[50];
    struct Booking bookings[MAX_BOOKINGS];
    int bookingCount;
};

void displayWelcomeMessage() {
    printf("Welcome to the Cheerful Hotel Management System!\n");
    printf("Where every stay is a happy stay!\n\n");
}

void addBooking(struct Hotel *hotel) {
    if (hotel->bookingCount >= MAX_BOOKINGS) {
        printf("Sorry, the hotel is fully booked! Please try again later.\n");
        return;
    }
    struct Booking newBooking;
    
    newBooking.bookingId = hotel->bookingCount + 1;
    printf("Enter guest name: ");
    scanf(" %[^\n]", newBooking.guestName);
    printf("Enter room type (Single/Double/Suite): ");
    scanf(" %[^\n]", newBooking.roomType);
    printf("Enter number of days: ");
    scanf("%d", &newBooking.days);
    
    hotel->bookings[hotel->bookingCount] = newBooking;
    hotel->bookingCount++;

    printf("Booking added successfully! Your booking ID is %d.\n", newBooking.bookingId);
}

void viewBookings(struct Hotel *hotel) {
    if (hotel->bookingCount == 0) {
        printf("No bookings found! Looks like it's a quiet day at the hotel.\n");
        return;
    }
    printf("Here are the current bookings at %s:\n", hotel->name);
    for (int i = 0; i < hotel->bookingCount; i++) {
        printf("Booking ID: %d, Guest Name: %s, Room Type: %s, Days: %d\n",
            hotel->bookings[i].bookingId,
            hotel->bookings[i].guestName,
            hotel->bookings[i].roomType,
            hotel->bookings[i].days);
    }
}

void cancelBooking(struct Hotel *hotel) {
    if (hotel->bookingCount == 0) {
        printf("No bookings to cancel! Remember, every booking brings joy!\n");
        return;
    }
    int bookingId;
    printf("Enter booking ID to cancel: ");
    scanf("%d", &bookingId);
    
    if (bookingId < 1 || bookingId > hotel->bookingCount) {
        printf("Invalid booking ID! Please make sure you enter a correct one.\n");
        return;
    }

    // Shift bookings to remove the canceled one.
    for (int i = bookingId - 1; i < hotel->bookingCount - 1; i++) {
        hotel->bookings[i] = hotel->bookings[i + 1];
    }
    hotel->bookingCount--;
    printf("Booking ID %d has been successfully canceled! We hope to see you again!\n", bookingId);
}

void displayMenu() {
    printf("Please choose an option:\n");
    printf("1. Add Booking\n");
    printf("2. View Bookings\n");
    printf("3. Cancel Booking\n");
    printf("4. Exit\n");
}

int main() {
    struct Hotel hotel;
    strcpy(hotel.name, "Cheerful Hotels");
    hotel.bookingCount = 0;

    displayWelcomeMessage();

    int choice;
    do {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addBooking(&hotel);
                break;
            case 2:
                viewBookings(&hotel);
                break;
            case 3:
                cancelBooking(&hotel);
                break;
            case 4:
                printf("Thank you for using the Cheerful Hotel Management System! Have a wonderful day!\n");
                break;
            default:
                printf("Oops! That was not a valid option! Please try again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}