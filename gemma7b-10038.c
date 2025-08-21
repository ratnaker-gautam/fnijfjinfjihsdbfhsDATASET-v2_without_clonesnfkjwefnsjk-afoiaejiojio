//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define MAX_CUSTOMERS 10

typedef struct Customer
{
    char name[20];
    int order_num;
    float total_bill;
} Customer;

Customer customers[MAX_CUSTOMERS];

void add_customer(char name[], int order_num, float total_bill)
{
    for (int i = 0; i < MAX_CUSTOMERS; i++)
    {
        if (customers[i].name[0] == '\0')
        {
            strcpy(customers[i].name, name);
            customers[i].order_num = order_num;
            customers[i].total_bill = total_bill;
            return;
        }
    }

    printf("Error: maximum number of customers reached.\n");
}

void print_customers()
{
    for (int i = 0; i < MAX_CUSTOMERS; i++)
    {
        if (customers[i].name[0] != '\0')
        {
            printf("Name: %s, Order Number: %d, Total Bill: %.2f\n", customers[i].name, customers[i].order_num, customers[i].total_bill);
        }
    }
}

int main()
{
    add_customer("John Doe", 123, 50.0);
    add_customer("Jane Doe", 456, 75.0);
    add_customer("Peter Pan", 984, 25.0);

    print_customers();

    return 0;
}