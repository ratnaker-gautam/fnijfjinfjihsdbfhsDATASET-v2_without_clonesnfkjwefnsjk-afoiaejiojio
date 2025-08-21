//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_GUESTS 10

typedef struct {
    int roomNumber;
    char guestName[50];
    int nights;
    int isVacant;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isVacant = 1; // 1 means vacant
    }
}

void checkIn() {
    int roomNum;
    char guest[50];
    int nights;

    printf("Enter Room Number (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNum);
    
    if (roomNum < 1 || roomNum > MAX_ROOMS || !hotel[roomNum - 1].isVacant) {
        printf("Room is either invalid or already occupied.\n");
        return;
    }

    printf("Enter Guest Name: ");
    scanf(" %[^\n]", guest);
    
    printf("Enter Number of Nights: ");
    scanf("%d", &nights);
    
    hotel[roomNum - 1].isVacant = 0;
    strncpy(hotel[roomNum - 1].guestName, guest, 50);
    hotel[roomNum - 1].nights = nights;

    printf("Check-in successful for %s in Room %d for %d nights.\n", guest, roomNum, nights);
}

void checkOut() {
    int roomNum;

    printf("Enter Room Number for check-out (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNum);
    
    if (roomNum < 1 || roomNum > MAX_ROOMS || hotel[roomNum - 1].isVacant) {
        printf("Room is invalid or already vacant.\n");
        return;
    }

    printf("Guest %s has checked out from Room %d. Have a great day!\n", hotel[roomNum - 1].guestName, roomNum);
    hotel[roomNum - 1].isVacant = 1; // Mark room as vacant
    hotel[roomNum - 1].guestName[0] = '\0'; // Clear guest name
    hotel[roomNum - 1].nights = 0; // Reset nights
}

void displayRooms() {
    printf("\n--- Hotel Status ---\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: ", hotel[i].roomNumber);
        if (hotel[i].isVacant) {
            printf("Vacant\n");
        } else {
            printf("Occupied by %s for %d nights\n", hotel[i].guestName, hotel[i].nights);
        }
    }
    printf("---------------------\n");
}

void investigate() {
    int roomNum;
    printf("Enter Room Number to Investigate (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNum);
    
    if (roomNum < 1 || roomNum > MAX_ROOMS) {
        printf("Room number is invalid.\n");
        return;
    }

    printf("Investigating Room %d...\n", roomNum);
    if (hotel[roomNum - 1].isVacant) {
        printf("The room is currently vacant. No suspicions here.\n");
    } else {
        printf("Room occupied by %s for %d nights.\n", hotel[roomNum - 1].guestName, hotel[roomNum - 1].nights);
        // As Holmes would, here's a tough deduction:
        if (hotel[roomNum - 1].nights > 3) {
            printf("Suspicious: Long stay! Perhaps Holmes should keep an eye on this guest.\n");
        } else {
            printf("No reason to suspect foul play.\n");
        }
    }
}

int main() {
    int choice;
    initializeRooms();

    do {
        printf("\n1. Check In\n2. Check Out\n3. Display Rooms\n4. Investigate Room\n5. Exit\n");
        printf("Select your option (1-5): ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: 
                checkIn(); 
                break;
            case 2: 
                checkOut(); 
                break;
            case 3: 
                displayRooms(); 
                break;
            case 4: 
                investigate(); 
                break;
            case 5: 
                printf("Exiting the Hotel Management System... Goodbye!\n");
                break;
            default: 
                printf("Invalid choice, please choose again.\n");
        }
    } while (choice != 5);

    return 0;
}