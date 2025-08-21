//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 1000

typedef struct {
    char name[50];
    int age;
    char address[100];
} Guest;

typedef struct {
    int roomNumber;
    Guest guest;
} Room;

int main() {
    int choice;
    char input[50];
    Guest guest;
    Room rooms[MAX_ROOMS];
    int numGuests = 0;

    // Initialize all rooms as empty
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = -1;
    }

    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Check-in\n");
        printf("2. Check-out\n");
        printf("3. View guest details\n");
        printf("4. View room details\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter guest name: ");
            scanf("%s", guest.name);
            printf("Enter guest age: ");
            scanf("%d", &guest.age);
            printf("Enter guest address: ");
            scanf("%s", guest.address);

            for (int i = 0; i < MAX_ROOMS; i++) {
                if (rooms[i].roomNumber == -1) {
                    rooms[i].roomNumber = i + 1;
                    rooms[i].guest = guest;
                    printf("Guest checked-in to room %d\n", rooms[i].roomNumber);
                    numGuests++;
                    break;
                }
            }

            if (numGuests == MAX_GUESTS) {
                printf("No rooms available\n");
            }

            break;

        case 2:
            printf("Enter guest name: ");
            scanf("%s", input);

            for (int i = 0; i < MAX_ROOMS; i++) {
                if (strcmp(rooms[i].guest.name, input) == 0) {
                    rooms[i].roomNumber = -1;
                    printf("Guest checked-out from room %d\n", rooms[i].roomNumber);
                    numGuests--;
                    break;
                }
            }

            if (numGuests == 0) {
                printf("All guests have checked-out\n");
            }

            break;

        case 3:
            printf("Enter guest name: ");
            scanf("%s", input);

            for (int i = 0; i < MAX_ROOMS; i++) {
                if (strcmp(rooms[i].guest.name, input) == 0) {
                    printf("Guest details:\n");
                    printf("Name: %s\n", rooms[i].guest.name);
                    printf("Age: %d\n", rooms[i].guest.age);
                    printf("Address: %s\n", rooms[i].guest.address);
                }
            }

            break;

        case 4:
            for (int i = 0; i < MAX_ROOMS; i++) {
                if (rooms[i].roomNumber!= -1) {
                    printf("Room %d is occupied by %s\n", rooms[i].roomNumber, rooms[i].guest.name);
                } else {
                    printf("Room %d is available\n", i + 1);
                }
            }

            break;

        case 5:
            exit(0);

        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}