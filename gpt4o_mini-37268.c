//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int room_number;
    char guest_name[MAX_NAME_LENGTH];
    int is_occupied;
} Room;

Room hotel_rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel_rooms[i].room_number = i + 1;
        hotel_rooms[i].is_occupied = 0; 
        strcpy(hotel_rooms[i].guest_name, "");
    }
}

void display_rooms() {
    printf("Room Number\tGuest Name\tStatus\n");
    printf("--------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel_rooms[i].is_occupied) {
            printf("%d\t\t%s\t\tOccupied\n", hotel_rooms[i].room_number, hotel_rooms[i].guest_name);
        } else {
            printf("%d\t\tN/A\t\tAvailable\n", hotel_rooms[i].room_number);
        }
    }
}

int check_in(char *guest_name, int room_number) {
    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return 0;
    }
    if (hotel_rooms[room_number - 1].is_occupied) {
        printf("Room %d is already occupied.\n", room_number);
        return 0;
    }
    hotel_rooms[room_number - 1].is_occupied = 1;
    strcpy(hotel_rooms[room_number - 1].guest_name, guest_name);
    printf("Check-in successful for %s in room %d\n", guest_name, room_number);
    return 1;
}

int check_out(int room_number) {
    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return 0;
    }
    if (!hotel_rooms[room_number - 1].is_occupied) {
        printf("Room %d is not occupied.\n", room_number);
        return 0;
    }
    hotel_rooms[room_number - 1].is_occupied = 0;
    strcpy(hotel_rooms[room_number - 1].guest_name, "");
    printf("Check-out successful for room %d\n", room_number);
    return 1;
}

void menu() {
    printf("\n********** Hotel Management System **********\n");
    printf("1. Display all rooms\n");
    printf("2. Check-in guest\n");
    printf("3. Check-out guest\n");
    printf("4. Exit\n");
    printf("**********************************************\n");
    printf("Enter your choice: ");
}

int main() {
    int choice, room_number;
    char guest_name[MAX_NAME_LENGTH];
    
    initialize_rooms();

    do {
        menu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                display_rooms();
                break;
            case 2:
                printf("Enter guest name: ");
                scanf("%s", guest_name);
                printf("Enter room number: ");
                scanf("%d", &room_number);
                check_in(guest_name, room_number);
                break;
            case 3:
                printf("Enter room number to check-out: ");
                scanf("%d", &room_number);
                check_out(room_number);
                break;
            case 4:
                printf("Exiting the system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);
    
    return 0;
}