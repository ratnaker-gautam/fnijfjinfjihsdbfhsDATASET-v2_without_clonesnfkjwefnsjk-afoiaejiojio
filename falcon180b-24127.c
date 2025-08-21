//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_BOOKINGS 500
#define MAX_GUESTS 1000
#define MAX_STAFF 100

typedef struct {
    char name[50];
    int age;
    char gender[10];
    char address[100];
    char contact[20];
} Guest;

typedef struct {
    char name[50];
    char designation[50];
    char contact[20];
} Staff;

typedef struct {
    int room_no;
    char guest_name[50];
    char check_in_date[20];
    char check_out_date[20];
} Booking;

typedef struct {
    int room_no;
    char guest_name[50];
    char check_in_date[20];
    char check_out_date[20];
    int total_amount;
} CompletedBooking;

typedef struct {
    int room_no;
    char guest_name[50];
    char check_in_date[20];
    char check_out_date[20];
    int total_amount;
    int status;
} PendingBooking;

typedef struct {
    int room_no;
    char guest_name[50];
    char check_in_date[20];
    char check_out_date[20];
    int total_amount;
    int status;
    int payment_method;
} PaymentPendingBooking;

typedef struct {
    int room_no;
    char guest_name[50];
    char check_in_date[20];
    char check_out_date[20];
    int total_amount;
    int status;
    int payment_method;
    int booking_id;
} ConfirmedBooking;

typedef struct {
    int booking_id;
    char guest_name[50];
    char check_in_date[20];
    char check_out_date[20];
    int total_amount;
    int status;
    int payment_method;
} BookingHistory;

int main() {
    return 0;
}