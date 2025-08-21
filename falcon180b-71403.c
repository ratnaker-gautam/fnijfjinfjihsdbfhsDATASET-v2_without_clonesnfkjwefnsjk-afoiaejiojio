//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_CUSTOMERS 1000
#define MAX_RESERVATIONS 2000

typedef struct {
    int id;
    char name[50];
    char address[100];
    char phone[20];
} customer;

typedef struct {
    int id;
    char type[20];
    int price;
    int availability;
} room;

typedef struct {
    int id;
    int customer_id;
    int room_id;
    char check_in_date[20];
    char check_out_date[20];
} reservation;

customer customers[MAX_CUSTOMERS];
room rooms[MAX_ROOMS];
reservation reservations[MAX_RESERVATIONS];

int num_customers = 0;
int num_rooms = 0;
int num_reservations = 0;

void add_customer(customer c) {
    customers[num_customers] = c;
    num_customers++;
}

void add_room(room r) {
    rooms[num_rooms] = r;
    num_rooms++;
}

void add_reservation(reservation r) {
    reservations[num_reservations] = r;
    num_reservations++;
}

void display_customers() {
    printf("Customer ID\tName\tAddress\tPhone\n");
    for (int i = 0; i < num_customers; i++) {
        printf("%d\t%s\t%s\t%s\n", customers[i].id, customers[i].name, customers[i].address, customers[i].phone);
    }
}

void display_rooms() {
    printf("Room ID\tType\tPrice\tAvailability\n");
    for (int i = 0; i < num_rooms; i++) {
        printf("%d\t%s\t%d\t%d\n", rooms[i].id, rooms[i].type, rooms[i].price, rooms[i].availability);
    }
}

void display_reservations() {
    printf("Reservation ID\tCustomer ID\tRoom ID\tCheck-in Date\tCheck-out Date\n");
    for (int i = 0; i < num_reservations; i++) {
        printf("%d\t%d\t%d\t%s\t%s\n", reservations[i].id, reservations[i].customer_id, reservations[i].room_id, reservations[i].check_in_date, reservations[i].check_out_date);
    }
}

int main() {
    // Add customers, rooms, and reservations as needed
    
    display_customers();
    display_rooms();
    display_reservations();
    
    return 0;
}