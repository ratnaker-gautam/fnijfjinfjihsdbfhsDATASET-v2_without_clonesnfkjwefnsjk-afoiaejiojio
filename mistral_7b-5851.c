//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: light-weight
#include <stdio.h>
#include <string.h>
#define NUM_ROOMS 10

typedef struct {
    int occupied;
    int room_number;
    char guest_name[50];
} Room;

Room rooms[NUM_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].occupied = 0;
        rooms[i].room_number = i + 1;
    }
}

int check_room_availability(int room_number) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (!rooms[i].occupied && rooms[i].room_number == room_number) {
            return i;
        }
    }
    return -1;
}

void book_room(int room_number, const char *guest_name) {
    int index = check_room_availability(room_number);
    if (index != -1) {
        strcpy(rooms[index].guest_name, guest_name);
        rooms[index].occupied = 1;
    } else {
        printf("Room %d is not available.\n", room_number);
    }
}

void display_occupancy() {
    printf("Current Occupancy:\n");
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (rooms[i].occupied) {
            printf("Room %d: Occupied by %s\n", rooms[i].room_number, rooms[i].guest_name);
        }
    }
}

int main() {
    initialize_rooms();
    int choice;
    int room_number;
    char guest_name[50];

    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Check Room Availability\n");
        printf("2. Book a Room\n");
        printf("3. Display Occupancy\n");
        printf("4. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter room number: ");
                scanf("%d", &room_number);
                int availability = check_room_availability(room_number);
                if (availability != -1) {
                    printf("Room %d is available.\n", room_number);
                } else {
                    printf("Room %d is not available.\n", room_number);
                }
                break;
            case 2:
                printf("Enter room number: ");
                scanf("%d", &room_number);
                printf("Enter guest name: ");
                scanf("%s", guest_name);
                book_room(room_number, guest_name);
                break;
            case 3:
                display_occupancy();
                break;
            case 4:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}