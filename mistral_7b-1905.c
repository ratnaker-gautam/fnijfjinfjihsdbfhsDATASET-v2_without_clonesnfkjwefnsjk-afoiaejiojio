//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int room_number;
    char check_in[10];
    char check_out[10];
    int is_vip;
} Guest;

typedef struct {
    Guest guests[100];
    int num_guests;
} Hotel;

void add_guest(Hotel* hotel, char name[], int room_number, char check_in[], char check_out[], int is_vip) {
    if (hotel->num_guests < 100) {
        strcpy(hotel->guests[hotel->num_guests].name, name);
        hotel->guests[hotel->num_guests].room_number = room_number;
        strcpy(hotel->guests[hotel->num_guests].check_in, check_in);
        strcpy(hotel->guests[hotel->num_guests].check_out, check_out);
        hotel->guests[hotel->num_guests].is_vip = is_vip;
        hotel->num_guests++;
    } else {
        printf("SHOCKED: Hotel is full!\n");
    }
}

void print_guests(Hotel hotel) {
    int i;
    printf("Guests in the hotel:\n");
    for (i = 0; i < hotel.num_guests; i++) {
        printf("Name: %s, Room number: %d, Check in: %s, Check out: %s, Is VIP: %s\n", hotel.guests[i].name, hotel.guests[i].room_number, hotel.guests[i].check_in, hotel.guests[i].check_out, (hotel.guests[i].is_vip == 1) ? "Yes" : "No");
    }
}

int main() {
    Hotel my_hotel;
    my_hotel.num_guests = 0;

    add_guest(&my_hotel, "John Doe", 101, "01-01-2022", "05-01-2022", 1);
    add_guest(&my_hotel, "Jane Doe", 102, "08-01-2022", "12-01-2022", 0);
    add_guest(&my_hotel, "Bob Smith", 103, "15-01-2022", "18-01-2022", 1);
    add_guest(&my_hotel, "Alice Johnson", 104, "20-01-2022", "23-01-2022", 1);
    add_guest(&my_hotel, "Mike Brown", 105, "25-01-2022", "28-01-2022", 0);

    printf("SHOCKED: There are now %d guests in the hotel!\n", my_hotel.num_guests);
    print_guests(my_hotel);

    return 0;
}