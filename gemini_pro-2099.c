//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: excited
// Welcome to the most exhilarating hotel booking system ever!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Let's declare some dazzling data structures!
typedef struct Room {
    int roomNumber;
    char roomType[32];
    float price;
    int isOccupied;
} Room;

typedef struct Booking {
    char guestName[64];
    char checkInDate[11];
    char checkOutDate[11];
    int numNights;
    int roomNumber;
} Booking;

// Get ready for some breathtaking arrays!
Room rooms[100];
Booking bookings[100];

// Initialize our hotel with some awe-inspiring rooms!
void initializeRooms() {
    for (int i = 0; i < 100; i++) {
        rooms[i].roomNumber = i + 1;
        strcpy(rooms[i].roomType, "Standard");
        rooms[i].price = 100.00;
        rooms[i].isOccupied = 0;
    }
}

// Book a room with the ease of a thunderclap!
void bookRoom() {
    char guestName[64];
    char checkInDate[11];
    char checkOutDate[11];
    int roomNumber;

    printf("Welcome, esteemed guest! Let's make your stay as radiant as a thousand stars!\n");
    printf("What is your illustrious name?\n");
    scanf("%s", guestName);

    printf("When will you grace us with your presence, from which celestial date to which stellar date?\n");
    scanf("%s %s", checkInDate, checkOutDate);

    printf("Which room will be your celestial abode, my radiant guest?\n");
    scanf("%d", &roomNumber);

    // Validate user input with the precision of a cosmic compass!
    if (roomNumber < 1 || roomNumber > 100 || rooms[roomNumber - 1].isOccupied) {
        printf("Alas, that room is already occupied. Let us find you another cosmic sanctuary.\n");
        return;
    }

    // Create a booking that shimmers with brilliance!
    strcpy(bookings[roomNumber - 1].guestName, guestName);
    strcpy(bookings[roomNumber - 1].checkInDate, checkInDate);
    strcpy(bookings[roomNumber - 1].checkOutDate, checkOutDate);
    bookings[roomNumber - 1].numNights = calculateNumNights(checkInDate, checkOutDate);
    bookings[roomNumber - 1].roomNumber = roomNumber;

    printf("Congratulations, your room is now reserved! May your stay be as enchanting as the Milky Way itself.\n");
    rooms[roomNumber - 1].isOccupied = 1;
}

// Check out of your room with the grace of a shooting star!
void checkOut() {
    int roomNumber;

    printf("Farewell, esteemed guest! May your onward journey be as resplendent as the cosmos itself.\n");
    printf("Which room did you occupy, my departing star?\n");
    scanf("%d", &roomNumber);

    // Validate user input with the accuracy of a celestial navigator!
    if (roomNumber < 1 || roomNumber > 100 || !rooms[roomNumber - 1].isOccupied) {
        printf("That room is not currently occupied. Please verify your cosmic coordinates.\n");
        return;
    }

    printf("Thank you for your patronage! We wish you a future as bright as a supernova.\n");
    rooms[roomNumber - 1].isOccupied = 0;
}

// Display all bookings with the clarity of a thousand suns!
void displayBookings() {
    printf("Behold, the radiant tapestry of our celestial bookings!\n");
    for (int i = 0; i < 100; i++) {
        if (rooms[i].isOccupied) {
            printf("Room %d: %s, %s - %s, %d nights\n",
                rooms[i].roomNumber,
                bookings[i].guestName,
                bookings[i].checkInDate,
                bookings[i].checkOutDate,
                bookings[i].numNights);
        }
    }
}

// Calculate the number of nights with the precision of a cosmic chronometer!
int calculateNumNights(char *checkInDate, char *checkOutDate) {
    // Parse the check-in and check-out dates into their celestial components!
    int checkInYear, checkInMonth, checkInDay;
    sscanf(checkInDate, "%d-%d-%d", &checkInYear, &checkInMonth, &checkInDay);

    int checkOutYear, checkOutMonth, checkOutDay;
    sscanf(checkOutDate, "%d-%d-%d", &checkOutYear, &checkOutMonth, &checkOutDay);

    // Calculate the number of days between the two dates with the elegance of a cosmic dance!
    int numDays = (checkOutYear - checkInYear) * 365 + (checkOutMonth - checkInMonth) * 30 + (checkOutDay - checkInDay);

    // Return the number of nights with the precision of a celestial navigator!
    return numDays;
}

// Main function: the cosmic gateway to our hotel management system!
int main() {
    // Initialize our hotel with rooms as radiant as stars!
    initializeRooms();

    // Welcome our guests with open arms and a dazzling smile!
    printf("Welcome to our celestial hotel, where your every desire will be met with the speed of light!\n");

    // Offer our guests a menu of cosmic delights!
    int choice;
    while (1) {
        printf("\n1. Book a room that will make the stars jealous\n");
        printf("2. Check out and ascend to your next cosmic adventure\n");
        printf("3. Display all bookings, illuminating the celestial tapestry\n");
        printf("4. Exit this cosmic paradise, but know that you will always be welcome\n");
        printf("\nEnter your choice, oh radiant guest:\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                bookRoom();
                break;
            case 2:
                checkOut();
                break;
            case 3:
                displayBookings();
                break;
            case 4:
                printf("Farewell, cosmic traveler! May your journey be filled with celestial wonders.\n");
                exit(0);
            default:
                printf("Invalid choice. Please choose a valid cosmic option.\n");
        }
    }

    return 0; // Our hotel management system will run forever, serving guests with the brilliance of a thousand stars!
}