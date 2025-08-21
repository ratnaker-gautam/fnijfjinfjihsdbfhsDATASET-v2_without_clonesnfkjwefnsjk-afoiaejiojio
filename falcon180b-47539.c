//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_PRODUCTS 1000
#define MAX_CATEGORIES 100
#define MAX_CUSTOMERS 1000
#define MAX_ORDERS 1000
#define MAX_ORDER_ITEMS 1000
#define MAX_SUPPLIERS 100
#define MAX_SUPPLIER_PRODUCTS 1000
#define MAX_REPORTS 100

enum {
    PRODUCT_ID = 1,
    CATEGORY_ID = 2,
    CUSTOMER_ID = 3,
    ORDER_ID = 4,
    ORDER_ITEM_ID = 5,
    SUPPLIER_ID = 6,
    SUPPLIER_PRODUCT_ID = 7
};

struct product {
    int id;
    char name[50];
    char description[100];
    float price;
    int quantity;
    int category_id;
    int supplier_id;
};

struct category {
    int id;
    char name[50];
};

struct customer {
    int id;
    char name[50];
    char address[100];
    char email[50];
    char phone[15];
};

struct order {
    int id;
    int customer_id;
    time_t order_date;
    int status;
    float total_price;
};

struct order_item {
    int id;
    int order_id;
    int product_id;
    int quantity;
    float price;
};

struct supplier {
    int id;
    char name[50];
};

struct supplier_product {
    int id;
    int supplier_id;
    int product_id;
    float price;
    int quantity;
};

struct report {
    int id;
    char name[50];
    char description[100];
    time_t generate_date;
};

int main() {
    return 0;
}