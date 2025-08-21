//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 20
#define MAX_NAME_LEN 50
#define MAX_DAYS 10

typedef struct {
    int room_number;
    char name[MAX_NAME_LEN];
    int check_in_date;
    int check_out_date;
    int is_occupied;
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].is_occupied = 0;
    }
}

void print_rooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].is_occupied) {
            printf("Room %d\n", rooms[i].room_number);
        }
    }
}

void book_room(int room_number, char* name, int check_in_date, int check_out_date) {
    if (room_number < 1 || room_number > MAX_ROOMS || rooms[room_number - 1].is_occupied) {
        printf("Error: Invalid room number or room is already occupied.\n");
        return;
    }

    strcpy(rooms[room_number - 1].name, name);
    rooms[room_number - 1].check_in_date = check_in_date;
    rooms[room_number - 1].check_out_date = check_out_date;
    rooms[room_number - 1].is_occupied = 1;
}

void check_in(int room_number) {
    if (room_number < 1 || room_number > MAX_ROOMS || rooms[room_number - 1].is_occupied) {
        printf("Error: Invalid room number or room is already occupied.\n");
        return;
    }

    rooms[room_number - 1].is_occupied = 1;
}

void check_out(int room_number) {
    if (room_number < 1 || room_number > MAX_ROOMS || !rooms[room_number - 1].is_occupied) {
        printf("Error: Invalid room number or room is not occupied.\n");
        return;
    }

    rooms[room_number - 1].is_occupied = 0;
}

int main() {
    int choice, room_number;
    char name[MAX_NAME_LEN];
    int check_in_date, check_out_date;

    initialize_rooms();

    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Book Room\n");
        printf("2. Check-in\n");
        printf("3. Check-out\n");
        printf("4. Display Available Rooms\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter room number: ");
                scanf("%d", &room_number);
                printf("Enter guest name: ");
                scanf("%s", name);
                printf("Enter check-in date (YYYY-MM-DD): ");
                scanf("%d%d%d", &check_in_date, &check_in_date, &check_in_date);
                printf("Enter check-out date (YYYY-MM-DD): ");
                scanf("%d%d%d", &check_out_date, &check_out_date, &check_out_date);
                book_room(room_number, name, check_in_date, check_out_date);
                break;
            case 2:
                printf("Enter room number: ");
                scanf("%d", &room_number);
                check_in(room_number);
                break;
            case 3:
                printf("Enter room number: ");
                scanf("%d", &room_number);
                check_out(room_number);
                break;
            case 4:
                print_rooms();
                break;
            case 5:
                printf("Exiting the system.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}