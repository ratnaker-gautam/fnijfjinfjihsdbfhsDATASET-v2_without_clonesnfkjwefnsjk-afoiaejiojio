//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20

struct guest {
    char name[50];
    char room_number[10];
    int check_in_time;
    int check_out_time;
};

struct room {
    char name[20];
    int capacity;
    int available;
};

int main() {
    // Declare global variables
    int i, j, k;
    struct guest guest[MAX_GUESTS];
    struct room room[MAX_ROOMS];

    // Initialize global variables
    for (i = 0; i < MAX_GUESTS; i++) {
        guest[i].name[0] = '\0';
        guest[i].room_number[0] = '\0';
        guest[i].check_in_time = 0;
        guest[i].check_out_time = 0;
    }

    for (i = 0; i < MAX_ROOMS; i++) {
        room[i].name[0] = '\0';
        room[i].capacity = 0;
        room[i].available = 0;
    }

    // Menu system
    while (1) {
        printf("Welcome to the C Hotel Management System!\n");
        printf("Please select an option from the following menu:\n");
        printf("1. Check-in a guest\n");
        printf("2. Check-out a guest\n");
        printf("3. View guest information\n");
        printf("4. Update room availability\n");
        printf("5. Quit\n");

        scanf("%d", &k);

        // Process user input
        switch (k) {
            case 1:
                // Check-in a guest
                printf("Enter the guest's name: ");
                fgets(guest[i].name, 50, stdin);
                printf("Enter the guest's room number: ");
                fgets(guest[i].room_number, 10, stdin);
                guest[i].check_in_time = time(NULL);
                break;

            case 2:
                // Check-out a guest
                printf("Enter the guest's name: ");
                fgets(guest[i].name, 50, stdin);
                printf("Enter the guest's room number: ");
                fgets(guest[i].room_number, 10, stdin);
                guest[i].check_out_time = time(NULL);
                break;

            case 3:
                // View guest information
                printf("Guest List:\n");
                for (i = 0; i < MAX_GUESTS; i++) {
                    printf("%d. %s (%s) - checked in at %d, checked out at %d\n", i + 1, guest[i].name, guest[i].room_number, guest[i].check_in_time, guest[i].check_out_time);
                }
                break;

            case 4:
                // Update room availability
                printf("Room Availability:\n");
                for (i = 0; i < MAX_ROOMS; i++) {
                    printf("%d. %s - available %d\n", i + 1, room[i].name, room[i].available);
                }
                break;

            case 5:
                // Quit
                printf("Goodbye!\n");
                exit(0);
                break;

            default:
                printf("Invalid input. Please try again.\n");
                break;
        }
    }

    return 0;
}