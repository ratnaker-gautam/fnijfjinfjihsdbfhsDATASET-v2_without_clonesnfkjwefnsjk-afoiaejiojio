//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100
#define MAX_BOOKINGS 100

struct room {
    int room_number;
    int room_type;
    int price;
    int availability;
};

struct guest {
    char name[50];
    int age;
    char address[100];
    char phone[15];
};

struct booking {
    int guest_id;
    int room_id;
    int check_in_date;
    int check_out_date;
    int total_price;
};

int main() {
    FILE *fptr;
    fptr = fopen("hotel_data.txt", "w");

    struct room rooms[MAX_ROOMS];
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].room_type = 1;
        rooms[i].price = 100;
        rooms[i].availability = 1;
    }

    fwrite(rooms, sizeof(struct room), MAX_ROOMS, fptr);

    struct guest guests[MAX_GUESTS];
    i = 0;
    while (i < MAX_GUESTS) {
        printf("Enter guest details:\n");
        printf("Name: ");
        scanf("%s", guests[i].name);
        printf("Age: ");
        scanf("%d", &guests[i].age);
        printf("Address: ");
        scanf("%s", guests[i].address);
        printf("Phone: ");
        scanf("%s", guests[i].phone);
        i++;
    }

    fwrite(guests, sizeof(struct guest), MAX_GUESTS, fptr);

    struct booking bookings[MAX_BOOKINGS];
    i = 0;
    while (i < MAX_BOOKINGS) {
        printf("Enter booking details:\n");
        printf("Guest ID: ");
        scanf("%d", &bookings[i].guest_id);
        printf("Room ID: ");
        scanf("%d", &bookings[i].room_id);
        printf("Check-in date (YYYY-MM-DD): ");
        scanf("%d", &bookings[i].check_in_date);
        printf("Check-out date (YYYY-MM-DD): ");
        scanf("%d", &bookings[i].check_out_date);
        bookings[i].total_price = rooms[bookings[i].room_id - 1].price * (bookings[i].check_out_date - bookings[i].check_in_date + 1);
        printf("Total price: $%d\n", bookings[i].total_price);
        i++;
    }

    fwrite(bookings, sizeof(struct booking), MAX_BOOKINGS, fptr);

    fclose(fptr);

    return 0;
}