//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("CLS");
    printf("Welcome to ABC Medical Store Management System!\n");
    printf("__________________________________\n");

    // Inventory Management
    int inventory[10] = {0, 10, 20, 30, 40, 50, 60, 70, 80, 90};
    int i = 0;
    for (i = 0; i < 10; i++)
    {
        printf("Item No. %d: %d units\n", i + 1, inventory[i]);
    }

    // Customer Management
    struct customer
    {
        char name[50];
        int contact;
        float balance;
    } customer[10] = {
        {"John Doe", 123456, 100.0},
        {"Jane Doe", 456789, 200.0},
        {"Peter Pan", 984123, 300.0}
    };
    int j = 0;
    for (j = 0; j < 3; j++)
    {
        printf("Name: %s, Contact: %d, Balance: %.2f\n", customer[j].name, customer[j].contact, customer[j].balance);
    }

    // Order Management
    struct order
    {
        char item_name[50];
        int quantity;
        float total_price;
    } order[10] = {
        {"Paracetamol", 20, 10.0},
        {"Ibuprofen", 15, 12.0},
        {"Cough Syrup", 10, 15.0}
    };
    int k = 0;
    for (k = 0; k < 3; k++)
    {
        printf("Item Name: %s, Quantity: %d, Total Price: %.2f\n", order[k].item_name, order[k].quantity, order[k].total_price);
    }

    // Billing Management
    float total_amount = 0.0;
    int l = 0;
    for (l = 0; l < 3; l++)
    {
        total_amount += order[l].total_price;
    }
    printf("Total Amount: %.2f\n", total_amount);

    system("PAUSE");
}