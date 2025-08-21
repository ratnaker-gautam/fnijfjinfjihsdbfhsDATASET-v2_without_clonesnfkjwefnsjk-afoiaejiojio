//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 10
#define MIN_NIGHTS 1

typedef struct {
    char name[50];
    char room[10];
    int checkin;
    int checkout;
    int nights;
} guest_t;

typedef struct {
    char name[20];
    int capacity;
    int occupied;
} room_t;

guest_t guests[MAX_GUESTS];
room_t rooms[MAX_ROOMS];

int main() {
    int i, j, k;
    char choice;

    // Initialize guests and rooms
    for (i = 0; i < MAX_GUESTS; i++) {
        strcpy(guests[i].name, "Unknown");
        guests[i].room[0] = '\0';
        guests[i].checkin = 0;
        guests[i].checkout = 0;
        guests[i].nights = 0;
    }

    for (j = 0; j < MAX_ROOMS; j++) {
        strcpy(rooms[j].name, "Unknown");
        rooms[j].capacity = 0;
        rooms[j].occupied = 0;
    }

    // Main loop
    do {
        // Print menu
        printf("Welcome to the C Hotel Management System\n");
        printf("Choose an option from the following menu:\n");
        printf("1. Check-in a guest\n");
        printf("2. Check-out a guest\n");
        printf("3. View guest information\n");
        printf("4. View room information\n");
        printf("5. Update room information\n");
        printf("6. Quit\n");

        // Get user input
        scanf("%d", &choice);

        // Handle user input
        switch (choice) {
            case 1:
                // Check-in a guest
                printf("Enter guest name: ");
                scanf("%s", guests[0].name);
                printf("Enter room number: ");
                scanf("%d", &guests[0].room[0]);
                guests[0].checkin = time(NULL);
                guests[0].nights = MIN_NIGHTS;
                break;

            case 2:
                // Check-out a guest
                for (i = 0; i < MAX_GUESTS; i++) {
                    if (guests[i].name[0] != '\0') {
                        guests[i].checkout = time(NULL);
                        guests[i].nights++;
                        break;
                    }
                }
                break;

            case 3:
                // View guest information
                for (i = 0; i < MAX_GUESTS; i++) {
                    if (guests[i].name[0] != '\0') {
                        printf("Guest: %s\n", guests[i].name);
                        printf("Room: %s\n", guests[i].room);
                        printf("Check-in: %d\n", guests[i].checkin);
                        printf("Check-out: %d\n", guests[i].checkout);
                        printf("Nights: %d\n", guests[i].nights);
                    }
                }
                break;

            case 4:
                // View room information
                for (j = 0; j < MAX_ROOMS; j++) {
                    if (rooms[j].name[0] != '\0') {
                        printf("Room: %s\n", rooms[j].name);
                        printf("Capacity: %d\n", rooms[j].capacity);
                        printf("Occupied: %d\n", rooms[j].occupied);
                    }
                }
                break;

            case 5:
                // Update room information
                for (j = 0; j < MAX_ROOMS; j++) {
                    if (rooms[j].name[0] != '\0') {
                        printf("Enter new capacity: ");
                        scanf("%d", &rooms[j].capacity);
                        printf("Enter new occupied: ");
                        scanf("%d", &rooms[j].occupied);
                        break;
                    }
                }
                break;

            case 6:
                // Quit
                exit(0);
                break;

            default:
                printf("Invalid input\n");
                break;
        }
    } while (1);

    return 0;
}