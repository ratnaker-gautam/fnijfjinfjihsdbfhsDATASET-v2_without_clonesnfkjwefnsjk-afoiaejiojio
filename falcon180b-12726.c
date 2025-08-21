//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: cheerful
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define SIZE 100

//Structure for customer
struct customer{
    char name[50];
    int age;
    char address[100];
    char phone[15];
    char email[50];
};

//Structure for room
struct room{
    int room_no;
    char type[20];
    int price;
    int status;
};

//Structure for booking
struct booking{
    int booking_id;
    char customer_name[50];
    int room_no;
    int check_in_date;
    int check_out_date;
    int total_price;
};

//Function to book a room
void book_room(struct room* room, struct booking* booking){
    strcpy(booking->customer_name, "John Doe");
    booking->room_no = room->room_no;
    booking->check_in_date = 20220202;
    booking->check_out_date = 20220205;
    booking->total_price = room->price * (booking->check_out_date - booking->check_in_date + 1);
}

//Main function
int main(){
    //Declare variables
    struct customer customer;
    struct room room;
    struct booking booking;

    //Initialize customer
    strcpy(customer.name, "John Doe");
    customer.age = 25;
    strcpy(customer.address, "123 Main St");
    strcpy(customer.phone, "123-456-7890");
    strcpy(customer.email, "johndoe@gmail.com");

    //Initialize room
    room.room_no = 101;
    strcpy(room.type, "Deluxe");
    room.price = 200;
    room.status = 1;

    //Book a room
    book_room(&room, &booking);

    //Print booking details
    printf("Booking ID: %d\n", booking.booking_id);
    printf("Customer Name: %s\n", booking.customer_name);
    printf("Room Type: %s\n", room.type);
    printf("Room No: %d\n", room.room_no);
    printf("Check-in Date: %d\n", booking.check_in_date);
    printf("Check-out Date: %d\n", booking.check_out_date);
    printf("Total Price: $%d\n", booking.total_price);

    return 0;
}