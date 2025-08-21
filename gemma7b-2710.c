//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define MAX_CUSTOMERS 10

typedef struct Customer
{
    char name[20];
    int order_num;
    float total_amount;
} Customer;

Customer customers[MAX_CUSTOMERS];

void add_customer(char name[], int order_num, float total_amount)
{
    int i = 0;
    for (i = 0; i < MAX_CUSTOMERS; i++)
    {
        if (customers[i].name[0] == '\0')
        {
            strcpy(customers[i].name, name);
            customers[i].order_num = order_num;
            customers[i].total_amount = total_amount;
            return;
        }
    }

    printf("Error: Maximum number of customers reached.\n");
}

void display_customers()
{
    int i = 0;
    for (i = 0; i < MAX_CUSTOMERS; i++)
    {
        if (customers[i].name[0] != '\0')
        {
            printf("Name: %s, Order Number: %d, Total Amount: %.2f\n", customers[i].name, customers[i].order_num, customers[i].total_amount);
        }
    }
}

int main()
{
    add_customer("John Doe", 101, 25.0);
    add_customer("Jane Doe", 102, 30.0);
    add_customer("Peter Pan", 103, 15.0);

    display_customers();

    return 0;
}