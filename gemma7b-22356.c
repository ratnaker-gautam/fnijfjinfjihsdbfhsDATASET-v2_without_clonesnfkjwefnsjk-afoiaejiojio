//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

// Define a structure for a medicine item
typedef struct MedicineItem
{
    char name[50];
    int quantity;
    float price;
} MedicineItem;

// Create an array of medicine items
MedicineItem items[100];

// Function to add a medicine item
void addItem(char name, int quantity, float price)
{
    for (int i = 0; i < 100; i++)
    {
        if (items[i].name[0] == '\0')
        {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    // If no empty slot is found, print an error message
    printf("Error: No empty slots in the inventory.\n");
}

// Function to search for a medicine item
void searchItem(char name)
{
    for (int i = 0; i < 100; i++)
    {
        if (strcmp(items[i].name, name) == 0)
        {
            printf("Name: %s\n", items[i].name);
            printf("Quantity: %d\n", items[i].quantity);
            printf("Price: %.2f\n", items[i].price);
            return;
        }
    }

    // If the item is not found, print an error message
    printf("Error: Item not found.\n");
}

// Function to update the quantity of a medicine item
void updateQuantity(char name, int quantity)
{
    for (int i = 0; i < 100; i++)
    {
        if (strcmp(items[i].name, name) == 0)
        {
            items[i].quantity = quantity;
            return;
        }
    }

    // If the item is not found, print an error message
    printf("Error: Item not found.\n");
}

// Function to delete a medicine item
void deleteItem(char name)
{
    for (int i = 0; i < 100; i++)
    {
        if (strcmp(items[i].name, name) == 0)
        {
            items[i].name[0] = '\0';
            items[i].quantity = 0;
            items[i].price = 0.0f;
            return;
        }
    }

    // If the item is not found, print an error message
    printf("Error: Item not found.\n");
}

int main()
{
    addItem("Acetaminophen", 100, 2.0f);
    addItem("Ibuprofen", 50, 2.5f);
    addItem("Tylenol", 75, 3.0f);

    searchItem("Acetaminophen");
    updateQuantity("Ibuprofen", 20);
    deleteItem("Tylenol");

    return 0;
}