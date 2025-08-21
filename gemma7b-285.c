//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define MAX_CUSTOMERS 10

typedef struct Customer {
    char name[20];
    int table_no;
    float total_bill;
} Customer;

Customer customers[MAX_CUSTOMERS];

void add_customer() {
    int i = 0;
    for (i = 0; customers[i].name[0] != '\0'; i++) {}
    customers[i].name[0] = '\0';
    customers[i].table_no = 0;
    customers[i].total_bill = 0.0f;
}

void calculate_bill() {
    int i = 0;
    for (i = 0; customers[i].name[0] != '\0'; i++) {
        customers[i].total_bill = 0.0f;
        // Calculate bill based on items ordered
        customers[i].total_bill += 10.0f;
        customers[i].total_bill += 20.0f;
        customers[i].total_bill += 30.0f;
    }
}

void print_bill() {
    int i = 0;
    for (i = 0; customers[i].name[0] != '\0'; i++) {
        printf("Customer: %s\n", customers[i].name);
        printf("Table No: %d\n", customers[i].table_no);
        printf("Total Bill: %.2f\n", customers[i].total_bill);
        printf("\n");
    }
}

int main() {
    add_customer();
    add_customer();
    calculate_bill();
    print_bill();

    return 0;
}