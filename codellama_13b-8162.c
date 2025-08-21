//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100
#define MAX_BOOKINGS 100

typedef struct {
    char name[20];
    int room_number;
    int arrival_date;
    int departure_date;
} guest_t;

typedef struct {
    char room_type[20];
    int room_number;
    int status;
    int cleaning_date;
} room_t;

typedef struct {
    int guest_count;
    guest_t guests[MAX_GUESTS];
    int room_count;
    room_t rooms[MAX_ROOMS];
    int booking_count;
    int bookings[MAX_BOOKINGS];
} hotel_t;

void init_hotel(hotel_t *hotel) {
    hotel->guest_count = 0;
    hotel->room_count = 0;
    hotel->booking_count = 0;
}

void add_guest(hotel_t *hotel, char *name, int room_number) {
    if (hotel->guest_count >= MAX_GUESTS) {
        printf("Maximum number of guests reached\n");
        return;
    }
    strcpy(hotel->guests[hotel->guest_count].name, name);
    hotel->guests[hotel->guest_count].room_number = room_number;
    hotel->guest_count++;
}

void add_room(hotel_t *hotel, char *room_type, int room_number, int status) {
    if (hotel->room_count >= MAX_ROOMS) {
        printf("Maximum number of rooms reached\n");
        return;
    }
    strcpy(hotel->rooms[hotel->room_count].room_type, room_type);
    hotel->rooms[hotel->room_count].room_number = room_number;
    hotel->rooms[hotel->room_count].status = status;
    hotel->room_count++;
}

void book_room(hotel_t *hotel, int guest_index, int room_index) {
    if (hotel->booking_count >= MAX_BOOKINGS) {
        printf("Maximum number of bookings reached\n");
        return;
    }
    hotel->bookings[hotel->booking_count] = guest_index;
    hotel->bookings[hotel->booking_count + 1] = room_index;
    hotel->booking_count += 2;
}

void print_hotel(hotel_t *hotel) {
    printf("Guest Count: %d\n", hotel->guest_count);
    for (int i = 0; i < hotel->guest_count; i++) {
        printf("Guest %d: %s\n", i, hotel->guests[i].name);
    }
    printf("Room Count: %d\n", hotel->room_count);
    for (int i = 0; i < hotel->room_count; i++) {
        printf("Room %d: %s\n", i, hotel->rooms[i].room_type);
    }
    printf("Booking Count: %d\n", hotel->booking_count);
    for (int i = 0; i < hotel->booking_count; i++) {
        printf("Booking %d: Guest %d, Room %d\n", i, hotel->bookings[i], hotel->bookings[i + 1]);
    }
}

int main() {
    hotel_t hotel;
    init_hotel(&hotel);
    add_guest(&hotel, "John", 1);
    add_guest(&hotel, "Jane", 2);
    add_guest(&hotel, "Bob", 3);
    add_room(&hotel, "Single", 1, 0);
    add_room(&hotel, "Double", 2, 0);
    add_room(&hotel, "Suite", 3, 0);
    book_room(&hotel, 0, 0);
    book_room(&hotel, 1, 1);
    book_room(&hotel, 2, 2);
    print_hotel(&hotel);
    return 0;
}