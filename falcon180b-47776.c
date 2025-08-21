//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_GUESTS 100
#define MAX_BOOKINGS 200
#define MAX_SERVICES 10

typedef struct {
    int room_no;
    char guest_name[50];
    char guest_address[100];
    char guest_phone[15];
    int num_nights;
    int total_cost;
} Booking;

typedef struct {
    int service_id;
    char service_name[50];
    float service_price;
} Service;

int main() {
    FILE *room_file, *guest_file, *booking_file, *service_file;
    room_file = fopen("rooms.txt", "r+");
    guest_file = fopen("guests.txt", "r+");
    booking_file = fopen("bookings.txt", "r+");
    service_file = fopen("services.txt", "r+");

    int room_count = 0, guest_count = 0, booking_count = 0, service_count = 0;

    fseek(room_file, 0, SEEK_END);
    room_count = ftell(room_file);
    rewind(room_file);

    fseek(guest_file, 0, SEEK_END);
    guest_count = ftell(guest_file);
    rewind(guest_file);

    fseek(booking_file, 0, SEEK_END);
    booking_count = ftell(booking_file);
    rewind(booking_file);

    fseek(service_file, 0, SEEK_END);
    service_count = ftell(service_file);
    rewind(service_file);

    printf("Total Rooms: %d\n", room_count);
    printf("Total Guests: %d\n", guest_count);
    printf("Total Bookings: %d\n", booking_count);
    printf("Total Services: %d\n", service_count);

    fclose(room_file);
    fclose(guest_file);
    fclose(booking_file);
    fclose(service_file);

    return 0;
}