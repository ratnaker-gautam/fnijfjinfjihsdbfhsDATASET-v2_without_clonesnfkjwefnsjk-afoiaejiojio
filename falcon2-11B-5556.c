//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

struct Hotel {
    char name[100];
    int rooms;
    int availableRooms;
    int occupancy;
};

typedef struct Hotel Hotel;

Hotel hotels[10];

void initHotels() {
    int i;
    for (i = 0; i < 10; i++) {
        hotels[i].name[0] = '\0';
        hotels[i].rooms = 0;
        hotels[i].availableRooms = 0;
        hotels[i].occupancy = 0;
    }
}

int main() {
    initHotels();

    int choice;
    char name[100];
    int roomNo;
    bool isAvailable;
    bool isBooking;
    bool isCheckedIn;

    do {
        printf("Welcome to the Hotel Management System\n");
        printf("1. Check room availability\n");
        printf("2. Book a room\n");
        printf("3. View customer information\n");
        printf("4. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter hotel name: ");
                scanf("%s", name);
                printf("Enter room number: ");
                scanf("%d", &roomNo);
                for (int i = 0; i < 10; i++) {
                    if (strcmp(name, hotels[i].name) == 0) {
                        if (hotels[i].rooms > 0) {
                            printf("%s has %d rooms available.\n", name, hotels[i].availableRooms);
                            hotels[i].availableRooms--;
                            break;
                        } else {
                            printf("%s has no available rooms.\n", name);
                        }
                    }
                }
                break;

            case 2:
                printf("Enter hotel name: ");
                scanf("%s", name);
                printf("Enter room number: ");
                scanf("%d", &roomNo);
                for (int i = 0; i < 10; i++) {
                    if (strcmp(name, hotels[i].name) == 0) {
                        if (hotels[i].availableRooms > 0) {
                            printf("%s has %d rooms available.\n", name, hotels[i].availableRooms);
                            hotels[i].availableRooms--;
                            hotels[i].rooms++;
                            printf("Room %d has been booked.\n", roomNo);
                            break;
                        } else {
                            printf("%s has no available rooms.\n", name);
                        }
                    }
                }
                break;

            case 3:
                printf("Enter hotel name: ");
                scanf("%s", name);
                for (int i = 0; i < 10; i++) {
                    if (strcmp(name, hotels[i].name) == 0) {
                        printf("Customer information for %s:\n", name);
                        printf("Rooms booked: %d\n", hotels[i].rooms);
                        printf("Occupancy: %d\n", hotels[i].occupancy);
                        break;
                    }
                }
                break;

            case 4:
                printf("Thank you for using the Hotel Management System. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 4);

    return 0;
}