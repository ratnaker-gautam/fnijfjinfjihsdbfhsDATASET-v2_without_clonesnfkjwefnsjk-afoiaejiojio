//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_CUSTOMERS 1000
#define MAX_RESERVATIONS 2000

typedef struct {
    int room_number;
    int customer_id;
    char check_in_date[20];
    char check_out_date[20];
    int reservation_id;
} Reservation;

typedef struct {
    int id;
    char name[50];
    char address[100];
    char phone_number[15];
} Customer;

typedef struct {
    int id;
    char type[20];
    int price;
    int availability;
} Room;

Reservation reservations[MAX_RESERVATIONS];
Customer customers[MAX_CUSTOMERS];
Room rooms[MAX_ROOMS];

int num_reservations = 0;
int num_customers = 0;
int num_rooms = 0;

void add_customer(char* name, char* address, char* phone_number) {
    Customer customer;
    strcpy(customer.name, name);
    strcpy(customer.address, address);
    strcpy(customer.phone_number, phone_number);
    customers[num_customers] = customer;
    num_customers++;
}

int get_customer_id(char* name) {
    for (int i = 0; i < num_customers; i++) {
        if (strcmp(customers[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_room(char* type, int price, int availability) {
    Room room;
    strcpy(room.type, type);
    room.price = price;
    room.availability = availability;
    rooms[num_rooms] = room;
    num_rooms++;
}

int get_room_id(char* type) {
    for (int i = 0; i < num_rooms; i++) {
        if (strcmp(rooms[i].type, type) == 0) {
            return i;
        }
    }
    return -1;
}

void add_reservation(int customer_id, int room_number, char* check_in_date, char* check_out_date) {
    Reservation reservation;
    reservation.customer_id = customer_id;
    reservation.room_number = room_number;
    strcpy(reservation.check_in_date, check_in_date);
    strcpy(reservation.check_out_date, check_out_date);
    reservations[num_reservations] = reservation;
    num_reservations++;
}

int main() {
    add_customer("John Doe", "123 Main St.", "555-1234");
    add_room("Standard", 100, 10);
    add_room("Suite", 200, 5);
    add_reservation(0, 0, "2022-01-01", "2022-01-05");
    return 0;
}