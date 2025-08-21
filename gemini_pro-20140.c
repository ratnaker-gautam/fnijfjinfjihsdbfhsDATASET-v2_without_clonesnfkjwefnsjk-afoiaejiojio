//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct guest {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    int room_number;
    int days_staying;
    float bill_amount;
};

struct hotel {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    int num_rooms;
    struct guest guests[100];
};

void add_guest(struct hotel *hotel, struct guest *guest) {
    strcpy(hotel->guests[hotel->num_rooms].name, guest->name);
    strcpy(hotel->guests[hotel->num_rooms].address, guest->address);
    strcpy(hotel->guests[hotel->num_rooms].phone, guest->phone);
    strcpy(hotel->guests[hotel->num_rooms].email, guest->email);
    hotel->guests[hotel->num_rooms].room_number = guest->room_number;
    hotel->guests[hotel->num_rooms].days_staying = guest->days_staying;
    hotel->guests[hotel->num_rooms].bill_amount = guest->bill_amount;
    hotel->num_rooms++;
}

void print_guest(struct guest *guest) {
    printf("Name: %s\n", guest->name);
    printf("Address: %s\n", guest->address);
    printf("Phone: %s\n", guest->phone);
    printf("Email: %s\n", guest->email);
    printf("Room Number: %d\n", guest->room_number);
    printf("Days Staying: %d\n", guest->days_staying);
    printf("Bill Amount: %.2f\n", guest->bill_amount);
}

void print_hotel(struct hotel *hotel) {
    printf("Name: %s\n", hotel->name);
    printf("Address: %s\n", hotel->address);
    printf("Phone: %s\n", hotel->phone);
    printf("Email: %s\n", hotel->email);
    printf("Number of Rooms: %d\n", hotel->num_rooms);
    for (int i = 0; i < hotel->num_rooms; i++) {
        printf("Guest %d:\n", i + 1);
        print_guest(&hotel->guests[i]);
        printf("\n");
    }
}

int main() {
    struct hotel hotel;
    strcpy(hotel.name, "The Grand Hotel");
    strcpy(hotel.address, "123 Main Street");
    strcpy(hotel.phone, "555-1212");
    strcpy(hotel.email, "info@grandhotel.com");
    hotel.num_rooms = 0;

    struct guest guest1;
    strcpy(guest1.name, "John Doe");
    strcpy(guest1.address, "123 Main Street");
    strcpy(guest1.phone, "555-1212");
    strcpy(guest1.email, "john.doe@gmail.com");
    guest1.room_number = 101;
    guest1.days_staying = 3;
    guest1.bill_amount = 200.00;

    struct guest guest2;
    strcpy(guest2.name, "Jane Doe");
    strcpy(guest2.address, "456 Oak Street");
    strcpy(guest2.phone, "555-1213");
    strcpy(guest2.email, "jane.doe@gmail.com");
    guest2.room_number = 102;
    guest2.days_staying = 4;
    guest2.bill_amount = 300.00;

    add_guest(&hotel, &guest1);
    add_guest(&hotel, &guest2);

    print_hotel(&hotel);

    return 0;
}