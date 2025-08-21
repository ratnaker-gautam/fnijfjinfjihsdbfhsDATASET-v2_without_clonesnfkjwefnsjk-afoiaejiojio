//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_BOOKINGS 100

// Define a structure to hold room information
typedef struct {
    int roomNumber;
    char type[20];
    float price;
    int isBooked;
} Room;

// Define a structure to hold booking information
typedef struct {
    int bookingID;
    char guestName[30];
    int roomNumber;
    char checkInDate[11];
    char checkOutDate[11];
} Booking;

// Function Prototypes
void initializeRooms(Room rooms[], int size);
void displayRooms(Room rooms[], int size);
int bookRoom(Room rooms[], int size, Booking bookings[], int *bookingCount);
void displayBookings(Booking bookings[], int bookingCount);
void writeToFile(Booking bookings[], int bookingCount);
void readFromFile(Booking bookings[], int *bookingCount);

// Main Function
int main() {
    Room rooms[MAX_ROOMS];
    Booking bookings[MAX_BOOKINGS];
    int bookingCount = 0;
    int choice;
    
    initializeRooms(rooms, MAX_ROOMS);
    readFromFile(bookings, &bookingCount);

    do {
        printf("\n=== Hotel Management System ===\n");
        printf("1. Display Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Display Bookings\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms(rooms, MAX_ROOMS);
                break;
            case 2:
                if (bookRoom(rooms, MAX_ROOMS, bookings, &bookingCount)) {
                    writeToFile(bookings, bookingCount);
                }
                break;
            case 3:
                displayBookings(bookings, bookingCount);
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

// Function Definitions
void initializeRooms(Room rooms[], int size) {
    for (int i = 0; i < size; i++) {
        rooms[i].roomNumber = i + 1;
        snprintf(rooms[i].type, sizeof(rooms[i].type), "Type %d", (i % 3) + 1);
        rooms[i].price = (i % 3 + 1) * 100;
        rooms[i].isBooked = 0; // 0 means available
    }
}

void displayRooms(Room rooms[], int size) {
    printf("\nAvailable Rooms:\n");
    printf("------------------------------------------------\n");
    printf("Room No\tType\tPrice\tStatus\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < size; i++) {
        if (!rooms[i].isBooked) {
            printf("%d\t%s\t%.2f\tAvailable\n", rooms[i].roomNumber, rooms[i].type, rooms[i].price);
        }
    }
}

int bookRoom(Room rooms[], int size, Booking bookings[], int *bookingCount) {
    int roomNumber;
    char guestName[30];
    char checkInDate[11];
    char checkOutDate[11];

    printf("Enter Guest Name: ");
    scanf("%s", guestName);
    printf("Enter Room Number to Book: ");
    scanf("%d", &roomNumber);
    printf("Enter Check-in Date (YYYY-MM-DD): ");
    scanf("%s", checkInDate);
    printf("Enter Check-out Date (YYYY-MM-DD): ");
    scanf("%s", checkOutDate);

    if (roomNumber < 1 || roomNumber > size || rooms[roomNumber - 1].isBooked) {
        printf("Room is not available.\n");
        return 0; // Booking failed
    }

    rooms[roomNumber - 1].isBooked = 1; // Mark the room as booked
    bookings[*bookingCount].bookingID = *bookingCount + 1;
    strcpy(bookings[*bookingCount].guestName, guestName);
    bookings[*bookingCount].roomNumber = roomNumber;
    strcpy(bookings[*bookingCount].checkInDate, checkInDate);
    strcpy(bookings[*bookingCount].checkOutDate, checkOutDate);
    (*bookingCount)++;

    printf("Room booked successfully!\n");
    return 1; // Booking succeeded
}

void displayBookings(Booking bookings[], int bookingCount) {
    printf("\nAll Bookings:\n");
    printf("------------------------------------------------\n");
    printf("Booking ID\tGuest Name\tRoom No\tCheck-in Date\tCheck-out Date\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < bookingCount; i++) {
        printf("%d\t\t%s\t\t%d\t%s\t\t%s\n",
               bookings[i].bookingID, bookings[i].guestName,
               bookings[i].roomNumber, bookings[i].checkInDate,
               bookings[i].checkOutDate);
    }
}

void writeToFile(Booking bookings[], int bookingCount) {
    FILE *file = fopen("bookings.txt", "w");
    if (file == NULL) {
        fprintf(stderr, "Error writing to file.\n");
        return;
    }
    for (int i = 0; i < bookingCount; i++) {
        fprintf(file, "%d,%s,%d,%s,%s\n", bookings[i].bookingID,
                bookings[i].guestName, bookings[i].roomNumber,
                bookings[i].checkInDate, bookings[i].checkOutDate);
    }
    fclose(file);
}

void readFromFile(Booking bookings[], int *bookingCount) {
    FILE *file = fopen("bookings.txt", "r");
    if (file == NULL) {
        return; // No previous bookings
    }

    while (fscanf(file, "%d,%[^,],%d,%[^,],%[^\n]", &bookings[*bookingCount].bookingID,
           bookings[*bookingCount].guestName,
           &bookings[*bookingCount].roomNumber,
           bookings[*bookingCount].checkInDate,
           bookings[*bookingCount].checkOutDate) != EOF) {
        (*bookingCount)++;
    }
    fclose(file);
}