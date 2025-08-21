//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 20
#define MAX_PHONE_LENGTH 15

typedef struct {
    char name[MAX_NAME_LENGTH][MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH][MAX_PHONE_LENGTH];
    int occupancy[MAX_ROOMS];
} Hotel;

void initializeHotel(Hotel *hotel) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel->occupancy[i] = 0;
    }
}

void checkIn(Hotel *hotel, int roomNumber, char name[MAX_NAME_LENGTH], char phone[MAX_PHONE_LENGTH]) {
    if (hotel->occupancy[roomNumber] == 0) {
        strcpy(hotel->name[roomNumber], name);
        strcpy(hotel->phone[roomNumber], phone);
        hotel->occupancy[roomNumber] = 1;
        printf("Check-in successful! Room number: %d\n", roomNumber);
    } else {
        printf("Room %d is already occupied.\n", roomNumber);
    }
}

void checkOut(Hotel *hotel, int roomNumber) {
    if (hotel->occupancy[roomNumber] == 1) {
        hotel->occupancy[roomNumber] = 0;
        printf("Check-out successful! Room number: %d\n", roomNumber);
    } else {
        printf("Room %d is vacant.\n", roomNumber);
    }
}

int main() {
    Hotel myHotel;
    int choice, roomNumber;
    char name[MAX_NAME_LENGTH], phone[MAX_PHONE_LENGTH];

    initializeHotel(&myHotel);

    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Check-in\n2. Check-out\n3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter room number: ");
                scanf("%d", &roomNumber);
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter phone number: ");
                scanf("%s", phone);
                checkIn(&myHotel, roomNumber, name, phone);
                break;
            case 2:
                printf("Enter room number: ");
                scanf("%d", &roomNumber);
                checkOut(&myHotel, roomNumber);
                break;
            case 3:
                printf("Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}