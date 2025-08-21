//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROOMS 100
#define MAX_CUSTOMERS 1000
#define MAX_BOOKINGS 1000
#define MAX_STAFF 100
#define MAX_ITEMS 100
#define MAX_CATEGORIES 10
#define MAX_ITEMS_PER_CATEGORY 50
#define MAX_TAXES 10
#define MAX_TAX_RATES 100

typedef struct {
    int id;
    char name[50];
    char address[100];
    char email[100];
    char phone[15];
} Customer;

typedef struct {
    int id;
    char name[50];
    char address[100];
    char email[100];
    char phone[15];
} Staff;

typedef struct {
    int id;
    char name[50];
    char description[100];
    double price;
    int quantity;
    int category_id;
} Item;

typedef struct {
    int id;
    char name[50];
} Category;

typedef struct {
    int id;
    char name[50];
    double rate;
} Tax;

typedef struct {
    int id;
    char name[50];
    double price;
    int category_id;
} Booking;

int main() {
    return 0;
}