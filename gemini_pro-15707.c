//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct guest {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    char checkin[11];
    char checkout[11];
    int room;
    float bill;
};

struct hotel {
    struct guest guests[100];
    int num_guests;
};

void add_guest(struct hotel *hotel, struct guest guest) {
    hotel->guests[hotel->num_guests] = guest;
    hotel->num_guests++;
}

void print_guests(struct hotel *hotel) {
    for (int i = 0; i < hotel->num_guests; i++) {
        printf("Guest %d:\n", i + 1);
        printf("  Name: %s\n", hotel->guests[i].name);
        printf("  Address: %s\n", hotel->guests[i].address);
        printf("  Phone: %s\n", hotel->guests[i].phone);
        printf("  Email: %s\n", hotel->guests[i].email);
        printf("  Checkin: %s\n", hotel->guests[i].checkin);
        printf("  Checkout: %s\n", hotel->guests[i].checkout);
        printf("  Room: %d\n", hotel->guests[i].room);
        printf("  Bill: %f\n", hotel->guests[i].bill);
    }
}

int main() {
    struct hotel hotel;
    hotel.num_guests = 0;

    struct guest guest1;
    strcpy(guest1.name, "John Smith");
    strcpy(guest1.address, "123 Main Street");
    strcpy(guest1.phone, "555-1212");
    strcpy(guest1.email, "john.smith@email.com");
    strcpy(guest1.checkin, "2023-03-01");
    strcpy(guest1.checkout, "2023-03-07");
    guest1.room = 101;
    guest1.bill = 200.00;

    add_guest(&hotel, guest1);

    struct guest guest2;
    strcpy(guest2.name, "Jane Doe");
    strcpy(guest2.address, "456 Elm Street");
    strcpy(guest2.phone, "555-1213");
    strcpy(guest2.email, "jane.doe@email.com");
    strcpy(guest2.checkin, "2023-03-02");
    strcpy(guest2.checkout, "2023-03-08");
    guest2.room = 102;
    guest2.bill = 250.00;

    add_guest(&hotel, guest2);

    print_guests(&hotel);

    return 0;
}