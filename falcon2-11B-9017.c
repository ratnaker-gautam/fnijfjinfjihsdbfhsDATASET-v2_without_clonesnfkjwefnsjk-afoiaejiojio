//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct guest {
    char name[50];
    int age;
    char country[50];
    char email[50];
    int checkin_date;
    int checkout_date;
};

struct hotel {
    char name[50];
    char address[50];
    char phone[20];
    char email[50];
    int num_rooms;
    int num_guests;
    struct guest guests[50];
};

struct hotel create_hotel(char name[], char address[], char phone[], char email[], int num_rooms, int num_guests[]) {
    struct hotel hotel;
    strcpy(hotel.name, name);
    strcpy(hotel.address, address);
    strcpy(hotel.phone, phone);
    strcpy(hotel.email, email);
    hotel.num_rooms = num_rooms;
    hotel.num_guests = num_guests;
    return hotel;
}

void display_hotel(struct hotel hotel) {
    printf("Hotel Name: %s\n", hotel.name);
    printf("Address: %s\n", hotel.address);
    printf("Phone: %s\n", hotel.phone);
    printf("Email: %s\n", hotel.email);
    printf("Number of Rooms: %d\n", hotel.num_rooms);
    printf("Number of Guests: %d\n", hotel.num_guests);
}

void add_guest(struct hotel hotel, struct guest guest) {
    hotel.num_guests++;
    strcpy(hotel.guests[hotel.num_guests-1].name, guest.name);
    hotel.guests[hotel.num_guests-1].age = guest.age;
    strcpy(hotel.guests[hotel.num_guests-1].country, guest.country);
    strcpy(hotel.guests[hotel.num_guests-1].email, guest.email);
    hotel.guests[hotel.num_guests-1].checkin_date = guest.checkin_date;
    hotel.guests[hotel.num_guests-1].checkout_date = guest.checkout_date;
}

void remove_guest(struct hotel hotel, int index) {
    hotel.num_guests--;
    strcpy(hotel.guests[index].name, "");
    hotel.guests[index].age = 0;
    strcpy(hotel.guests[index].country, "");
    strcpy(hotel.guests[index].email, "");
    hotel.guests[index].checkin_date = 0;
    hotel.guests[index].checkout_date = 0;
}

int main() {
    srand(time(NULL));
    struct hotel hotel;
    char name[50];
    char address[50];
    char phone[20];
    char email[50];
    int num_rooms = 10;
    int num_guests[10];
    for (int i = 0; i < 10; i++) {
        num_guests[i] = rand() % 10 + 1;
    }
    hotel = create_hotel("ABC Hotel", "123 Main Street", "555-1234", "info@abchotel.com", num_rooms, num_guests);
    display_hotel(hotel);
    struct guest guest;
    for (int i = 0; i < 10; i++) {
        guest.name[0] = 'G';
        guest.name[1] = 'u';
        guest.name[2] = 'e';
        guest.name[3] ='s';
        guest.name[4] = '\0';
        guest.age = i+1;
        guest.country[0] = 'C';
        guest.country[1] = 'a';
        guest.country[2] = 'n';
        guest.country[3] = 'a';
        guest.country[4] = 'd';
        guest.country[5] = 'a';
        guest.country[6] = '.';
        guest.country[7] = '\0';
        guest.email[0] = 'j';
        guest.email[1] = 'o';
        guest.email[2] = 'h';
        guest.email[3] = 'n';
        guest.email[4] = '.';
        guest.email[5] ='s';
        guest.email[6] = 't';
        guest.email[7] = 'a';
        guest.email[8] = 'r';
        guest.email[9] = 't';
        guest.email[10] = '.';
        guest.email[11] = 'c';
        guest.email[12] = 'o';
        guest.email[13] ='m';
        guest.email[14] = '\0';
        guest.checkin_date = 1 + rand() % 10;
        guest.checkout_date = 1 + rand() % 10;
        add_guest(hotel, guest);
    }
    display_hotel(hotel);
    remove_guest(hotel, 5);
    display_hotel(hotel);
    return 0;
}