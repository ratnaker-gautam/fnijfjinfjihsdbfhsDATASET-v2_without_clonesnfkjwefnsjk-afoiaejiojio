//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100
#define MAX_BOOKINGS 100
#define MAX_PAYMENTS 100
#define MAX_STAFF 100
#define MAX_MENU_ITEMS 100
#define MAX_ORDERS 100
#define MAX_ORDER_ITEMS 100
#define MAX_CATEGORIES 100
#define MAX_EXPENSES 100
#define MAX_EXPENSE_ITEMS 100

typedef struct {
    int roomNo;
    char guestName[50];
    char guestAddress[100];
    char guestPhone[15];
    char guestEmail[50];
    int numGuests;
    int numNights;
    float totalCost;
    int checkInDate;
    int checkOutDate;
} Booking;

typedef struct {
    int bookingId;
    int guestId;
    int roomId;
    int numGuests;
    int numNights;
    float totalCost;
    int checkInDate;
    int checkOutDate;
} Payment;

typedef struct {
    int staffId;
    char staffName[50];
    char staffAddress[100];
    char staffPhone[15];
    char staffEmail[50];
    int salary;
    int dept;
} Staff;

typedef struct {
    int menuItemId;
    char menuItemName[50];
    float price;
    int categoryId;
} MenuItem;

typedef struct {
    int orderId;
    int guestId;
    int bookingId;
    int staffId;
    int numItems;
    float totalCost;
} Order;

typedef struct {
    int orderItemId;
    int orderId;
    int menuItemId;
    int quantity;
    float price;
} OrderItem;

typedef struct {
    int expenseId;
    int categoryId;
    char expenseName[50];
    float amount;
} Expense;

typedef struct {
    int expenseItemId;
    int expenseId;
    char expenseItemName[50];
    float amount;
} ExpenseItem;

int main() {
    return 0;
}