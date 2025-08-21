//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 50
#define MAX_NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];
    int daysStayed;
    int isOccupied;
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isOccupied = 0;
        strcpy(hotelRooms[i].guestName, "None");
        hotelRooms[i].daysStayed = 0;
    }
}

void displayRooms() {
    printf("\n--- Current Room Occupancy ---\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isOccupied) {
            printf("Room %d: Occupied by %s for %d days\n",
                   hotelRooms[i].roomNumber,
                   hotelRooms[i].guestName,
                   hotelRooms[i].daysStayed);
        } else {
            printf("Room %d: Available for Noble Guests\n", hotelRooms[i].roomNumber);
        }
    }
}

void checkIn() {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];
    int days;

    printf("Enter the room number for your stay (1 to %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Alas! The room number is invalid.\n");
        return;
    }

    if (hotelRooms[roomNumber - 1].isOccupied) {
        printf("This room doth already harbor another noble guest!\n");
        return;
    }

    printf("Enter your esteemed name: ");
    scanf(" %[^\n]%*c", guestName); // Includes spaces in the name

    printf("How many days dost thou intend to stay? ");
    scanf("%d", &days);
    
    hotelRooms[roomNumber - 1].isOccupied = 1;
    strcpy(hotelRooms[roomNumber - 1].guestName, guestName);
    hotelRooms[roomNumber - 1].daysStayed = days;

    printf("A warm welcome to you, %s! Your room is prepared!\n", guestName);
}

void checkOut() {
    int roomNumber;

    printf("Enter the room number from whence you shall depart (1 to %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Alas! The room number is invalid.\n");
        return;
    }

    if (!hotelRooms[roomNumber - 1].isOccupied) {
        printf("No noble guest resides in this chamber!\n");
        return;
    }

    printf("Fare thee well, dear %s! Thanks for staying with us!\n",
           hotelRooms[roomNumber - 1].guestName);
    hotelRooms[roomNumber - 1].isOccupied = 0;
    strcpy(hotelRooms[roomNumber - 1].guestName, "None");
    hotelRooms[roomNumber - 1].daysStayed = 0;
}

void displayMenu() {
    printf("\n--- Noble Hotel Management System ---\n");
    printf("1. View Current Room Occupancy\n");
    printf("2. Check-In a Noble Guest\n");
    printf("3. Check-Out a Noble Guest\n");
    printf("4. Exit the System\n");
}

int main() {
    initializeRooms();
    int choice;

    while (1) {
        displayMenu();
        printf("Choose thine action (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                checkIn();
                break;
            case 3:
                checkOut();
                break;
            case 4:
                printf("Thank thee for visiting our establishment! Until we meet again!\n");
                exit(0);
            default:
                printf("Good morrow! That choice beeth invalid!\n");
        }
    }
    return 0;
}