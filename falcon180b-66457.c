//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100
#define MAX_BOOKINGS 1000
#define MAX_CUSTOMERS 1000
#define MAX_STAFF 100
#define MAX_ITEMS 100

typedef struct {
    int id;
    char name[50];
    char address[100];
    char phone[15];
    char email[50];
} Guest;

typedef struct {
    int id;
    char name[50];
    char address[100];
    char phone[15];
    char email[50];
} Customer;

typedef struct {
    int id;
    char name[50];
    char address[100];
    char phone[15];
    char email[50];
} Staff;

typedef struct {
    int id;
    int room_no;
    char name[50];
    char address[100];
    char phone[15];
    char email[50];
} Booking;

typedef struct {
    int id;
    int quantity;
    char name[50];
    float price;
} Item;

typedef struct {
    int id;
    int room_no;
    int customer_id;
    int staff_id;
    int total_price;
} Bill;

int main() {
    return 0;
}