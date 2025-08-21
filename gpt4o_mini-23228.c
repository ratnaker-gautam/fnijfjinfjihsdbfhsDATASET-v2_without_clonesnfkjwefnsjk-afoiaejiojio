//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define NAME_LENGTH 50

typedef struct {
    int room_number;
    char guest_name[NAME_LENGTH];
    int is_booked; // 0 if not booked, 1 if booked
} Room;

void display_welcome_message() {
    printf("********************************************\n");
    printf("       WELCOME TO HAPPY HOTEL SYSTEM      \n");
    printf("********************************************\n");
}

void initialize_rooms(Room rooms[], int count) {
    for (int i = 0; i < count; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].is_booked = 0; // initialize as not booked
        rooms[i].guest_name[0] = '\0'; // empty name
    }
}

void display_rooms(Room rooms[], int count) {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < count; i++) {
        if (!rooms[i].is_booked) {
            printf("Room Number: %d - Available\n", rooms[i].room_number);
        } else {
            printf("Room Number: %d - Booked by %s\n", rooms[i].room_number, rooms[i].guest_name);
        }
    }
}

void book_room(Room rooms[], int count) {
    int room_choice;
    char guest[NAME_LENGTH];

    printf("Enter Room Number to Book: ");
    scanf("%d", &room_choice);
    
    if (room_choice < 1 || room_choice > count) {
        printf("Invalid room number! Please try again.\n");
        return;
    }

    if (rooms[room_choice - 1].is_booked) {
        printf("Sorry! Room %d is already booked.\n", room_choice);
    } else {
        printf("Enter Guest Name: ");
        scanf("%s", guest);
        rooms[room_choice - 1].is_booked = 1;
        strcpy(rooms[room_choice - 1].guest_name, guest);
        printf("Congrats! Room %d has been booked successfully for %s.\n", room_choice, guest);
    }
}

void check_out(Room rooms[], int count) {
    int room_choice;

    printf("Enter Room Number to Check Out: ");
    scanf("%d", &room_choice);
    
    if (room_choice < 1 || room_choice > count) {
        printf("Invalid room number! Please try again.\n");
        return;
    }

    if (!rooms[room_choice - 1].is_booked) {
        printf("Room %d is already available!\n", room_choice);
    } else {
        printf("Goodbye %s! You have checked out from Room %d successfully.\n",
               rooms[room_choice - 1].guest_name, room_choice);
        rooms[room_choice - 1].is_booked = 0;
        rooms[room_choice - 1].guest_name[0] = '\0'; // Reset guest name
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    int choice;
    display_welcome_message();
    initialize_rooms(rooms, MAX_ROOMS);

    while(1) {
        printf("\nMenu:\n");
        printf("1. Display Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Check Out\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                display_rooms(rooms, MAX_ROOMS);
                break;
            case 2:
                book_room(rooms, MAX_ROOMS);
                break;
            case 3:
                check_out(rooms, MAX_ROOMS);
                break;
            case 4:
                printf("Thank you for visiting Happy Hotel! Have a great day!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}