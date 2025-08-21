//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SERVER_PORT 8080

typedef struct Medicine
{
    char name[20];
    int quantity;
    float price;
} Medicine;

Medicine medicines[100];

void addMedicine(char name[], int quantity, float price)
{
    int i = 0;
    for (; i < 100; i++)
    {
        if (medicines[i].name[0] == '\0')
        {
            strcpy(medicines[i].name, name);
            medicines[i].quantity = quantity;
            medicines[i].price = price;
            return;
        }
    }

    printf("Error: Medicine list is full.\n");
}

void searchMedicine(char name[])
{
    int i = 0;
    for (; i < 100; i++)
    {
        if (strcmp(medicines[i].name, name) == 0)
        {
            printf("Name: %s\n", medicines[i].name);
            printf("Quantity: %d\n", medicines[i].quantity);
            printf("Price: %.2f\n", medicines[i].price);
            return;
        }
    }

    printf("Error: Medicine not found.\n");
}

int main()
{
    addMedicine("Paracetamol", 100, 2.0);
    addMedicine("Ibuprofen", 50, 2.5);
    addMedicine("Acetaminophen", 75, 3.0);

    searchMedicine("Paracetamol");
    searchMedicine("Ibuprofen");

    return 0;
}