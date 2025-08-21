//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

typedef struct hotel
{
    int id;
    char name[50];
    int rooms;
    int guests;
} hotel;

int main()
{
    hotel h1 = {1, "ABC Hotel", 50, 0};

    printf("Welcome to the ABC Hotel Management System.\n");
    printf("1. Add Room\n");
    printf("2. Add Guest\n");
    printf("3. Check Room Availability\n");
    printf("4. Check Guest Details\n");
    printf("5. Exit\n");

    int choice;
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            add_room(&h1);
            break;
        case 2:
            add_guest(&h1);
            break;
        case 3:
            check_room_availability(&h1);
            break;
        case 4:
            check_guest_details(&h1);
            break;
        case 5:
            exit(0);
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}

void add_room(hotel *h)
{
    printf("Enter the number of rooms to add: ");
    int num_rooms;
    scanf("%d", &num_rooms);

    h->rooms += num_rooms;
    h->guests += num_rooms;

    printf("Rooms added successfully.\n");
}

void add_guest(hotel *h)
{
    printf("Enter the number of guests to add: ");
    int num_guests;
    scanf("%d", &num_guests);

    h->guests += num_guests;

    printf("Guests added successfully.\n");
}

void check_room_availability(hotel *h)
{
    printf("Room availability: %d/%d\n", h->rooms, h->guests);
}

void check_guest_details(hotel *h)
{
    printf("Guest details: %s\n", h->name);
}