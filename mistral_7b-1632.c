//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 15

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    int room_number;
    int is_occupied;
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        strcpy(rooms[i].name, "");
        strcpy(rooms[i].phone, "");
        rooms[i].room_number = i + 1;
        rooms[i].is_occupied = 0;
    }
}

int find_available_room() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].is_occupied) {
            return i + 1;
        }
    }
    return -1;
}

void check_in(const char* name, const char* phone, int room_number) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].room_number == room_number && !rooms[i].is_occupied) {
            strcpy(rooms[i].name, name);
            strcpy(rooms[i].phone, phone);
            rooms[i].is_occupied = 1;
            printf("Check-in successful!\nRoom number: %d\n", room_number);
            return;
        }
    }
    printf("Error: Room %d not found or already occupied.\n", room_number);
}

void check_out(int room_number) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].room_number == room_number && rooms[i].is_occupied) {
            strcpy(rooms[i].name, "");
            strcpy(rooms[i].phone, "");
            rooms[i].is_occupied = 0;
            printf("Check-out successful!\nRoom number: %d\n", room_number);
            return;
        }
    }
    printf("Error: Room %d not found or not occupied.\n", room_number);
}

int main() {
    initialize_rooms();

    int choice;
    int room_number;
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];

    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Check-in\n");
        printf("2. Check-out\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter your name: ");
                scanf("%s", name);
                printf("Enter your phone number: ");
                scanf("%s", phone);
                room_number = find_available_room();
                if (room_number != -1) {
                    check_in(name, phone, room_number);
                }
                break;
            case 2:
                printf("Enter room number to check-out: ");
                scanf("%d", &room_number);
                check_out(room_number);
                break;
            case 3:
                printf("Thank you for using our Hotel Management System. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}