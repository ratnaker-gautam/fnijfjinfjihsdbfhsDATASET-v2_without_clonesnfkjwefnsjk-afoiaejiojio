//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: rigorous
#include<stdio.h>
#include<string.h>

void addStock(int *stock_count, int *total_stock)
{
    *stock_count = *stock_count + *total_stock;
}

void addCustomer(int *customer_count, int *total_customers)
{
    *customer_count = *customer_count + *total_customers;
}

void addSales(int *sales_count, int *total_sales)
{
    *sales_count = *sales_count + *total_sales;
}

void viewStock(int stock_count, char *stock_items[])
{
    printf("Stock Items: \n");
    for(int i = 0; i < stock_count; i++)
    {
        printf("%s \n", stock_items[i]);
    }
}

void viewCustomers(int customer_count, char *customers[])
{
    printf("Customers: \n");
    for(int i = 0; i < customer_count; i++)
    {
        printf("%s \n", customers[i]);
    }
}

void viewSales(int sales_count, int total_sales)
{
    printf("Sales: \n");
    printf("%d \n", total_sales);
}

void generateReports(int stock_count, int customer_count, int sales_count)
{
    printf("Stock: %d \n", stock_count);
    printf("Customers: %d \n", customer_count);
    printf("Sales: %d \n", sales_count);
}

void exit()
{
    printf("Exiting... \n");
    return;
}

int main()
{
    int stock_count = 0, customer_count = 0, sales_count = 0;
    char stock_items[100][50];
    char customers[100][50];

    while(1)
    {
        printf("Enter number of stock items: ");
        scanf("%d", &stock_count);

        if(stock_count == -1)
            break;

        addStock(&stock_count, &stock_count);

        printf("Enter stock items: ");
        for(int i = 0; i < stock_count; i++)
        {
            scanf("%s", stock_items[i]);
        }
    }

    while(1)
    {
        printf("Enter number of customers: ");
        scanf("%d", &customer_count);

        if(customer_count == -1)
            break;

        addCustomer(&customer_count, &customer_count);

        printf("Enter customers: ");
        for(int i = 0; i < customer_count; i++)
        {
            scanf("%s", customers[i]);
        }
    }

    while(1)
    {
        printf("Enter number of sales: ");
        scanf("%d", &sales_count);

        if(sales_count == -1)
            break;

        addSales(&sales_count, &sales_count);

        printf("Enter sales: ");
        scanf("%d", &sales_count);
    }

    printf("1. View Stock \n2. View Customers \n3. View Sales \n4. Generate Reports \n5. Exit \n");
    int choice;
    scanf("%d", &choice);

    switch(choice)
    {
        case 1:
            viewStock(stock_count, stock_items);
            break;
        case 2:
            viewCustomers(customer_count, customers);
            break;
        case 3:
            viewSales(sales_count, sales_count);
            break;
        case 4:
            generateReports(stock_count, customer_count, sales_count);
            break;
        case 5:
            exit();
            break;
    }

    return 0;
}