//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50

typedef struct {
    int room_number;
    char guest_name[MAX_NAME_LEN];
    int nights_stayed;
    float cost_per_night;
} Room;

Room hotel[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].room_number = i + 1;
        strcpy(hotel[i].guest_name, "Available");
        hotel[i].nights_stayed = 0;
        hotel[i].cost_per_night = 0.0;
    }
}

void display_rooms() {
    printf("Room Number\tGuest Name\tNights Stayed\tCost Per Night\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t%d\t\t%.2f\n", hotel[i].room_number, hotel[i].guest_name, hotel[i].nights_stayed, hotel[i].cost_per_night);
    }
}

void check_in() {
    int room_number;
    char guest_name[MAX_NAME_LEN];
    int nights;
    float cost_per_night;

    printf("Enter Room Number (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);

    if (room_number < 1 || room_number > MAX_ROOMS || strcmp(hotel[room_number - 1].guest_name, "Available") != 0) {
        printf("Room is not available or invalid room number!\n");
        return;
    }

    printf("Enter Guest Name: ");
    scanf("%s", guest_name);
    
    printf("Enter Number of Nights: ");
    scanf("%d", &nights);
    
    printf("Enter Cost Per Night: ");
    scanf("%f", &cost_per_night);

    // Assigning data to the room
    strcpy(hotel[room_number - 1].guest_name, guest_name);
    hotel[room_number - 1].nights_stayed = nights;
    hotel[room_number - 1].cost_per_night = cost_per_night;
    
    printf("Check-in successful for %s in room %d!\n", guest_name, room_number);
}

void check_out() {
    int room_number;
    printf("Enter Room Number to Check Out (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    
    if (room_number < 1 || room_number > MAX_ROOMS || strcmp(hotel[room_number - 1].guest_name, "Available") == 0) {
        printf("Room is not currently occupied or invalid room number!\n");
        return;
    }

    printf("Guest %s checked out from room %d. Total cost: %.2f\n", hotel[room_number - 1].guest_name, room_number, hotel[room_number - 1].nights_stayed * hotel[room_number - 1].cost_per_night);
    
    // Reset the room to available
    strcpy(hotel[room_number - 1].guest_name, "Available");
    hotel[room_number - 1].nights_stayed = 0;
    hotel[room_number - 1].cost_per_night = 0.0;
}

void display_menu() {
    printf("\n--- Hotel Management System ---\n");
    printf("1. Display Rooms\n");
    printf("2. Check-in Guest\n");
    printf("3. Check-out Guest\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    int choice;
    initialize_rooms();

    do {
        display_menu();
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                display_rooms();
                break;
            case 2:
                check_in();
                break;
            case 3:
                check_out();
                break;
            case 4:
                printf("Exiting the system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
                break;
        }
    } while (choice != 4);
    
    return 0;
}