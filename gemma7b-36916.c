//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store medicine information
struct medicine
{
    char name[20];
    int quantity;
    float price;
};

// Create an array of structures to store medicine information
struct medicine medicines[100];

// Function to add a new medicine to the array
void add_medicine(char name, int quantity, float price)
{
    int i = 0;
    for (i = 0; medicines[i].name[0] != '\0'; i++)
    {
        // If the array is full, allocate more memory
        if (i == 99)
        {
            printf("Error: The array is full.\n");
            return;
        }
    }

    // Copy the medicine information into the array
    strcpy(medicines[i].name, name);
    medicines[i].quantity = quantity;
    medicines[i].price = price;
}

// Function to search for a medicine by name
struct medicine* search_medicine(char name)
{
    int i = 0;
    for (i = 0; medicines[i].name[0] != '\0'; i++)
    {
        // If the medicine name is found, return the medicine structure
        if (strcmp(medicines[i].name, name) == 0)
        {
            return &medicines[i];
        }
    }

    // If the medicine name is not found, return NULL
    return NULL;
}

// Function to update the quantity of a medicine
void update_quantity(char name, int quantity)
{
    struct medicine* medicine = search_medicine(name);

    // If the medicine is found, update its quantity
    if (medicine)
    {
        medicine->quantity = quantity;
    }
}

// Function to update the price of a medicine
void update_price(char name, float price)
{
    struct medicine* medicine = search_medicine(name);

    // If the medicine is found, update its price
    if (medicine)
    {
        medicine->price = price;
    }
}

int main()
{
    // Add some medicines to the array
    add_medicine("Acetaminophen", 100, 5.0);
    add_medicine("Ibuprofen", 50, 6.0);
    add_medicine("Tylenol", 25, 4.5);

    // Search for a medicine by name
    struct medicine* medicine = search_medicine("Acetaminophen");

    // If the medicine is found, print its information
    if (medicine)
    {
        printf("Name: %s\n", medicine->name);
        printf("Quantity: %d\n", medicine->quantity);
        printf("Price: %.2f\n", medicine->price);
    }

    // Update the quantity of a medicine
    update_quantity("Ibuprofen", 75);

    // Update the price of a medicine
    update_price("Tylenol", 5.25);

    // Search for the updated medicine information
    medicine = search_medicine("Tylenol");

    // If the medicine is found, print its updated information
    if (medicine)
    {
        printf("Name: %s\n", medicine->name);
        printf("Quantity: %d\n", medicine->quantity);
        printf("Price: %.2f\n", medicine->price);
    }

    return 0;
}