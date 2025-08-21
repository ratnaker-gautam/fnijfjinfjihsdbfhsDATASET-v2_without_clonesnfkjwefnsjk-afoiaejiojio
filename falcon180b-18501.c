//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 1000

struct room {
    int number;
    int is_available;
    int guest_id;
};

struct guest {
    int id;
    char name[100];
    int room_number;
    int days_stayed;
};

int main() {
    struct room rooms[MAX_ROOMS];
    struct guest guests[MAX_GUESTS];
    int num_rooms = 0, num_guests = 0;

    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].number = i + 1;
        rooms[i].is_available = 1;
        rooms[i].guest_id = -1;
    }

    while (1) {
        printf("Welcome to the Hotel Management System!\n");
        printf("1. Check-in\n2. Check-out\n3. View guest list\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            if (num_rooms >= MAX_ROOMS) {
                printf("Sorry, no rooms available.\n");
            } else {
                int room_number;
                for (int i = 0; i < MAX_ROOMS; i++) {
                    if (rooms[i].is_available) {
                        rooms[i].is_available = 0;
                        rooms[i].guest_id = num_guests;
                        printf("Room %d assigned to guest %d.\n", rooms[i].number, num_guests);
                        num_rooms++;
                        break;
                    }
                }
            }
            break;
        case 2:
            printf("Enter guest ID: ");
            int guest_id;
            scanf("%d", &guest_id);
            for (int i = 0; i < num_guests; i++) {
                if (guests[i].id == guest_id) {
                    rooms[guests[i].room_number].is_available = 1;
                    rooms[guests[i].room_number].guest_id = -1;
                    printf("Guest %d has checked out of room %d.\n", guest_id, guests[i].room_number);
                    num_guests--;
                    break;
                }
            }
            break;
        case 3:
            printf("Guest list:\n");
            for (int i = 0; i < num_guests; i++) {
                printf("%d. %s (Room %d)\n", guests[i].id, guests[i].name, guests[i].room_number);
            }
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}