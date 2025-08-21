//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: high level of detail
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_PRODUCTS 1000
#define MAX_CUSTOMERS 1000
#define MAX_ORDERS 1000
#define MAX_ORDER_ITEMS 1000
#define MAX_CATEGORIES 1000
#define MAX_EMPLOYEES 1000

typedef struct {
    int id;
    char name[50];
    char address[100];
    char contact[15];
} Customer;

typedef struct {
    int id;
    char name[50];
    char address[100];
    char contact[15];
} Employee;

typedef struct {
    int id;
    char name[50];
    char description[200];
    float price;
    int quantity;
    int category_id;
} Product;

typedef struct {
    int id;
    char name[50];
} Category;

typedef struct {
    int order_id;
    int product_id;
    int quantity;
    float price;
    char status;
} OrderItem;

typedef struct {
    int id;
    int customer_id;
    int order_date;
    int order_status;
} Order;

typedef struct {
    int id;
    char name[50];
    int category_id;
} SubCategory;

int main() {
    return 0;
}