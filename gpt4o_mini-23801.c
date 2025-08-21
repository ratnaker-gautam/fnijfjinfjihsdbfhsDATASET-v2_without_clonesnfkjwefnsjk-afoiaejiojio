//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int room_id;
    char guest_name[MAX_NAME_LENGTH];
    int is_occupied;
} Room;

typedef struct {
    char name[MAX_NAME_LENGTH];
    char cyborg_id[MAX_NAME_LENGTH];
    char credit_chip[MAX_NAME_LENGTH];
    float wallet_balance;
} Guest;

Room rooms[MAX_ROOMS];
Guest guests[MAX_GUESTS];
int total_rooms = 0;
int total_guests = 0;

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; ++i) {
        rooms[i].room_id = i + 1;
        rooms[i].is_occupied = 0;  // All rooms are unoccupied at the start
    }
}

void add_guest() {
    if (total_guests < MAX_GUESTS) {
        Guest new_guest;
        printf("Enter guest name: ");
        scanf(" %[^\n]", new_guest.name);
        printf("Enter guest's cyborg ID: ");
        scanf(" %[^\n]", new_guest.cyborg_id);
        printf("Enter guest's credit chip ID: ");
        scanf(" %[^\n]", new_guest.credit_chip);
        new_guest.wallet_balance = 1000.0;  // Initial wallet balance for guests
        
        guests[total_guests++] = new_guest;
        printf("Guest %s added successfully!\n", new_guest.name);
    } else {
        printf("Maximum number of guests reached!\n");
    }
}

void check_in() {
    int room_choice;
    printf("Available rooms:\n");
    for (int i = 0; i < MAX_ROOMS; ++i) {
        if (!rooms[i].is_occupied) {
            printf("Room ID: %d\n", rooms[i].room_id);
        }
    }

    printf("Choose a room to check-in (Room ID): ");
    scanf("%d", &room_choice);
    
    if (room_choice < 1 || room_choice > MAX_ROOMS || rooms[room_choice - 1].is_occupied) {
        printf("Invalid room choice!\n");
        return;
    }
    
    if (total_guests == 0) {
        printf("No guests to check in!\n");
        return;
    }
    
    char guest_name[MAX_NAME_LENGTH];
    printf("Enter guest name for check-in: ");
    scanf(" %[^\n]", guest_name);
    
    for (int i = 0; i < total_guests; ++i) {
        if (strcmp(guests[i].name, guest_name) == 0) {
            rooms[room_choice - 1].is_occupied = 1;
            strcpy(rooms[room_choice - 1].guest_name, guest_name);
            printf("Guest %s checked into room %d successfully!\n", guest_name, room_choice);
            return;
        }
    }
    
    printf("Guest not found!\n");
}

void check_out() {
    int room_choice;
    printf("Enter room ID to check out: ");
    scanf("%d", &room_choice);
    
    if (room_choice < 1 || room_choice > MAX_ROOMS || !rooms[room_choice - 1].is_occupied) {
        printf("Invalid room choice!\n");
        return;
    }
    
    printf("Guest %s checked out from room %d successfully!\n", rooms[room_choice - 1].guest_name, room_choice);
    rooms[room_choice - 1].is_occupied = 0;  // Free up the room
    strcpy(rooms[room_choice - 1].guest_name, "");  // Clear guest name
}

void view_rooms() {
    printf("Room Status:\n");
    for (int i = 0; i < total_rooms; ++i) {
        if (rooms[i].is_occupied) {
            printf("Room ID: %d is occupied by %s\n", rooms[i].room_id, rooms[i].guest_name);
        } else {
            printf("Room ID: %d is available\n", rooms[i].room_id);
        }
    }
}

int main() {
    int choice;
    initialize_rooms();
    
    while (1) {
        printf("=== Cyberpunk Hotel Management System ===\n");
        printf("1. Add Guest\n");
        printf("2. Check In\n");
        printf("3. Check Out\n");
        printf("4. View Rooms\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                add_guest();
                break;
            case 2:
                check_in();
                break;
            case 3:
                check_out();
                break;
            case 4:
                view_rooms();
                break;
            case 5:
                printf("Exiting the Cyberpunk Hotel Management System...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}