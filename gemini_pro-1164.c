//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Guest {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    int room_no;
    int days_staying;
    float bill_amount;
};

struct Hotel {
    char hotel_name[50];
    char address[100];
    char phone[20];
    char email[50];
    int num_rooms;
    struct Guest guests[100];
};

void add_guest(struct Hotel *hotel, struct Guest guest) {
    int i;
    for (i = 0; i < hotel->num_rooms; i++) {
        if (hotel->guests[i].room_no == 0) {
            hotel->guests[i] = guest;
            hotel->num_rooms++;
            break;
        }
    }
}

void remove_guest(struct Hotel *hotel, int room_no) {
    int i;
    for (i = 0; i < hotel->num_rooms; i++) {
        if (hotel->guests[i].room_no == room_no) {
            hotel->guests[i].room_no = 0;
            hotel->num_rooms--;
            break;
        }
    }
}

void calculate_bill(struct Hotel *hotel, int room_no) {
    int i;
    for (i = 0; i < hotel->num_rooms; i++) {
        if (hotel->guests[i].room_no == room_no) {
            hotel->guests[i].bill_amount = hotel->guests[i].days_staying * 100;
            break;
        }
    }
}

void print_guest_details(struct Hotel *hotel, int room_no) {
    int i;
    for (i = 0; i < hotel->num_rooms; i++) {
        if (hotel->guests[i].room_no == room_no) {
            printf("Guest Name: %s\n", hotel->guests[i].name);
            printf("Address: %s\n", hotel->guests[i].address);
            printf("Phone: %s\n", hotel->guests[i].phone);
            printf("Email: %s\n", hotel->guests[i].email);
            printf("Room No: %d\n", hotel->guests[i].room_no);
            printf("Days Staying: %d\n", hotel->guests[i].days_staying);
            printf("Bill Amount: %.2f\n", hotel->guests[i].bill_amount);
            break;
        }
    }
}

int main() {
    struct Hotel hotel;
    strcpy(hotel.hotel_name, "The Grand Hotel");
    strcpy(hotel.address, "123 Main Street");
    strcpy(hotel.phone, "555-1212");
    strcpy(hotel.email, "info@thegrandhotel.com");
    hotel.num_rooms = 0;

    struct Guest guest1;
    strcpy(guest1.name, "John Doe");
    strcpy(guest1.address, "123 Any Street");
    strcpy(guest1.phone, "555-1212");
    strcpy(guest1.email, "john.doe@email.com");
    guest1.room_no = 101;
    guest1.days_staying = 3;
    guest1.bill_amount = 0;

    struct Guest guest2;
    strcpy(guest2.name, "Jane Doe");
    strcpy(guest2.address, "456 Any Street");
    strcpy(guest2.phone, "555-1212");
    strcpy(guest2.email, "jane.doe@email.com");
    guest2.room_no = 102;
    guest2.days_staying = 5;
    guest2.bill_amount = 0;

    add_guest(&hotel, guest1);
    add_guest(&hotel, guest2);

    calculate_bill(&hotel, 101);
    calculate_bill(&hotel, 102);

    print_guest_details(&hotel, 101);
    print_guest_details(&hotel, 102);

    remove_guest(&hotel, 102);

    printf("Number of rooms: %d\n", hotel.num_rooms);

    return 0;
}