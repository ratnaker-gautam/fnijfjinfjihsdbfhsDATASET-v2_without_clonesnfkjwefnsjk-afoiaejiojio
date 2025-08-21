//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define MAX_CUSTOMERS 10

typedef struct Customer
{
    char name[50];
    int table_no;
    float total_bill;
} Customer;

Customer customers[MAX_CUSTOMERS];

void add_customer(char name[], int table_no, float total_bill)
{
    for (int i = 0; i < MAX_CUSTOMERS; i++)
    {
        if (customers[i].name[0] == '\0')
        {
            strcpy(customers[i].name, name);
            customers[i].table_no = table_no;
            customers[i].total_bill = total_bill;
            return;
        }
    }

    // If no empty slot found, expand the array
    printf("Error: Customer list full.\n");
}

void calculate_bill(float item_price, int quantity)
{
    float total_amount = item_price * quantity;
    for (int i = 0; i < MAX_CUSTOMERS; i++)
    {
        if (strcmp(customers[i].name, "Guest") == 0)
        {
            customers[i].total_bill += total_amount;
        }
    }
}

void print_bill()
{
    for (int i = 0; i < MAX_CUSTOMERS; i++)
    {
        if (customers[i].name[0] != '\0')
        {
            printf("Customer: %s, Table No: %d, Total Bill: %.2f\n", customers[i].name, customers[i].table_no, customers[i].total_bill);
        }
    }
}

int main()
{
    add_customer("John Doe", 10, 50.0);
    add_customer("Jane Doe", 12, 70.0);
    add_customer("Guest", 14, 20.0);

    calculate_bill(10.0, 2);
    calculate_bill(15.0, 3);

    print_bill();

    return 0;
}