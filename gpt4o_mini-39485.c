//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: minimalist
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

Room hotel[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].room_number = i + 1;
        hotel[i].is_occupied = 0;
        strcpy(hotel[i].guest_name, "None");
    }
}

void check_in() {
    int room_number;
    char name[MAX_NAME_LENGTH];
    printf("Enter room number (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    if (room_number < 1 || room_number > MAX_ROOMS || hotel[room_number - 1].is_occupied) {
        printf("Invalid room number or room already occupied! Try again.\n");
        return;
    }
    printf("Enter guest name: ");
    scanf(" %[^\n]", name);
    hotel[room_number - 1].is_occupied = 1;
    strcpy(hotel[room_number - 1].guest_name, name);
    printf("Checked in %s to room %d.\n", name, room_number);
}

void check_out() {
    int room_number;
    printf("Enter room number to check out (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    if (room_number < 1 || room_number > MAX_ROOMS || !hotel[room_number - 1].is_occupied) {
        printf("Invalid room number or room already empty! Try again.\n");
        return;
    }
    printf("Checked out %s from room %d.\n", hotel[room_number - 1].guest_name, room_number);
    hotel[room_number - 1].is_occupied = 0;
    strcpy(hotel[room_number - 1].guest_name, "None");
}

void display_rooms() {
    printf("Room Status:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: %s\n", hotel[i].room_number, hotel[i].is_occupied ? hotel[i].guest_name : "Available");
    }
}

void display_menu() {
    printf("\nHotel Management System\n");
    printf("1. Check In\n");
    printf("2. Check Out\n");
    printf("3. Display Room Status\n");
    printf("4. Exit\n");
    printf("Select an option: ");
}

int main() {
    int choice;
    initialize_rooms();

    while (1) {
        display_menu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                check_in();
                break;
            case 2:
                check_out();
                break;
            case 3:
                display_rooms();
                break;
            case 4:
                printf("Exiting the program. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice! Please select again.\n");
        }
    }

    return 0;
}