//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct room {
    int room_no;
    char room_type;
    int price;
    int status;
};

struct customer {
    int cust_id;
    char name[50];
    char address[100];
    char phone[20];
};

struct booking {
    int booking_id;
    int room_no;
    int cust_id;
    char check_in_date[20];
    char check_out_date[20];
};

struct hotel {
    struct room rooms[100];
    struct customer customers[100];
    struct booking bookings[100];
    int num_rooms;
    int num_customers;
    int num_bookings;
};

void add_room(struct hotel *hotel, int room_no, char room_type, int price) {
    hotel->rooms[hotel->num_rooms].room_no = room_no;
    hotel->rooms[hotel->num_rooms].room_type = room_type;
    hotel->rooms[hotel->num_rooms].price = price;
    hotel->rooms[hotel->num_rooms].status = 0;
    hotel->num_rooms++;
}

void add_customer(struct hotel *hotel, int cust_id, char *name, char *address, char *phone) {
    hotel->customers[hotel->num_customers].cust_id = cust_id;
    strcpy(hotel->customers[hotel->num_customers].name, name);
    strcpy(hotel->customers[hotel->num_customers].address, address);
    strcpy(hotel->customers[hotel->num_customers].phone, phone);
    hotel->num_customers++;
}

void add_booking(struct hotel *hotel, int booking_id, int room_no, int cust_id, char *check_in_date, char *check_out_date) {
    hotel->bookings[hotel->num_bookings].booking_id = booking_id;
    hotel->bookings[hotel->num_bookings].room_no = room_no;
    hotel->bookings[hotel->num_bookings].cust_id = cust_id;
    strcpy(hotel->bookings[hotel->num_bookings].check_in_date, check_in_date);
    strcpy(hotel->bookings[hotel->num_bookings].check_out_date, check_out_date);
    hotel->num_bookings++;
}

void display_rooms(struct hotel *hotel) {
    printf("Room No.\tRoom Type\tPrice\tStatus\n");
    for (int i = 0; i < hotel->num_rooms; i++) {
        printf("%d\t\t%c\t\t%d\t\t%s\n", hotel->rooms[i].room_no, hotel->rooms[i].room_type, hotel->rooms[i].price, hotel->rooms[i].status ? "Occupied" : "Available");
    }
}

void display_customers(struct hotel *hotel) {
    printf("Cust. ID\tName\t\tAddress\t\t\tPhone\n");
    for (int i = 0; i < hotel->num_customers; i++) {
        printf("%d\t\t%s\t\t%s\t\t%s\n", hotel->customers[i].cust_id, hotel->customers[i].name, hotel->customers[i].address, hotel->customers[i].phone);
    }
}

void display_bookings(struct hotel *hotel) {
    printf("Booking ID\tRoom No.\tCust. ID\tCheck-In Date\tCheck-Out Date\n");
    for (int i = 0; i < hotel->num_bookings; i++) {
        printf("%d\t\t%d\t\t%d\t\t%s\t\t%s\n", hotel->bookings[i].booking_id, hotel->bookings[i].room_no, hotel->bookings[i].cust_id, hotel->bookings[i].check_in_date, hotel->bookings[i].check_out_date);
    }
}

int main() {
    struct hotel hotel;
    hotel.num_rooms = 0;
    hotel.num_customers = 0;
    hotel.num_bookings = 0;

    // Add some rooms
    add_room(&hotel, 101, 'S', 1000);
    add_room(&hotel, 102, 'D', 1500);
    add_room(&hotel, 103, 'S', 1200);
    add_room(&hotel, 104, 'D', 1800);
    add_room(&hotel, 105, 'S', 1100);

    // Add some customers
    add_customer(&hotel, 1, "John Smith", "123 Main Street, Anytown, CA", "555-1212");
    add_customer(&hotel, 2, "Jane Doe", "456 Elm Street, Anytown, CA", "555-1213");
    add_customer(&hotel, 3, "Peter Jones", "789 Oak Street, Anytown, CA", "555-1214");
    add_customer(&hotel, 4, "Mary Johnson", "1011 Pine Street, Anytown, CA", "555-1215");
    add_customer(&hotel, 5, "Michael Brown", "1213 Birch Street, Anytown, CA", "555-1216");

    // Add some bookings
    add_booking(&hotel, 1, 101, 1, "2023-03-01", "2023-03-03");
    add_booking(&hotel, 2, 102, 2, "2023-03-04", "2023-03-06");
    add_booking(&hotel, 3, 103, 3, "2023-03-07", "2023-03-09");
    add_booking(&hotel, 4, 104, 4, "2023-03-10", "2023-03-12");
    add_booking(&hotel, 5, 105, 5, "2023-03-13", "2023-03-15");

    // Display the rooms
    printf("Rooms:\n");
    display_rooms(&hotel);

    // Display the customers
    printf("\nCustomers:\n");
    display_customers(&hotel);

    // Display the bookings
    printf("\nBookings:\n");
    display_bookings(&hotel);

    return 0;
}