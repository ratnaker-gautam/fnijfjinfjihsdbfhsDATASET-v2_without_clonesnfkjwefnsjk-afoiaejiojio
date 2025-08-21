//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_GUESTS 100
#define MAX_BOOKINGS 200

typedef struct {
    int room_number;
    char guest_name[50];
    int num_nights;
    int total_cost;
} Booking;

typedef struct {
    int num_rooms;
    int num_guests;
    int revenue;
} HotelStats;

void add_booking(Booking* bookings, int num_bookings, int room_number, char* guest_name, int num_nights, int cost_per_night) {
    if (num_bookings >= MAX_BOOKINGS) {
        printf("Error: No more bookings available.\n");
        return;
    }

    strcpy(bookings[num_bookings].guest_name, guest_name);
    bookings[num_bookings].room_number = room_number;
    bookings[num_bookings].num_nights = num_nights;
    bookings[num_bookings].total_cost = num_nights * cost_per_night;

    num_bookings++;
}

void display_bookings(Booking* bookings, int num_bookings) {
    printf("Bookings:\n");
    for (int i = 0; i < num_bookings; i++) {
        printf("Guest name: %s, Room number: %d, Nights: %d, Total cost: $%d\n", bookings[i].guest_name, bookings[i].room_number, bookings[i].num_nights, bookings[i].total_cost);
    }
}

void calculate_stats(Booking* bookings, int num_bookings, HotelStats* stats) {
    stats->num_rooms = 0;
    stats->num_guests = 0;
    stats->revenue = 0;

    for (int i = 0; i < num_bookings; i++) {
        stats->num_rooms++;
        stats->num_guests += bookings[i].num_nights;
        stats->revenue += bookings[i].total_cost;
    }
}

int main() {
    Booking bookings[MAX_BOOKINGS];
    int num_bookings = 0;

    add_booking(bookings, num_bookings, 101, "John Smith", 3, 100);
    add_booking(bookings, num_bookings, 102, "Jane Doe", 2, 150);

    display_bookings(bookings, num_bookings);

    HotelStats stats;
    calculate_stats(bookings, num_bookings, &stats);

    printf("Hotel stats:\n");
    printf("Number of rooms: %d\n", stats.num_rooms);
    printf("Number of guests: %d\n", stats.num_guests);
    printf("Revenue: $%d\n", stats.revenue);

    return 0;
}