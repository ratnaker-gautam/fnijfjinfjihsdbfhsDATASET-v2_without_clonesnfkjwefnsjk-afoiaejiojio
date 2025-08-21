//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a medicine
typedef struct Medicine
{
    char name[20];
    char dosage[20];
    int quantity;
    float price;
} Medicine;

// Create an array of medicines
Medicine medicines[100];

// Function to add a medicine to the array
void addMedicine(char *name, char *dosage, int quantity, float price)
{
    for (int i = 0; i < 100; i++)
    {
        if (medicines[i].name[0] == '\0')
        {
            strcpy(medicines[i].name, name);
            strcpy(medicines[i].dosage, dosage);
            medicines[i].quantity = quantity;
            medicines[i].price = price;
            return;
        }
    }

    // If no empty slot is found, allocate a new medicine
    printf("Error: The array is full.\n");
}

// Function to search for a medicine
void searchMedicine(char *name)
{
    for (int i = 0; i < 100; i++)
    {
        if (strcmp(medicines[i].name, name) == 0)
        {
            printf("Name: %s\n", medicines[i].name);
            printf("Dosage: %s\n", medicines[i].dosage);
            printf("Quantity: %d\n", medicines[i].quantity);
            printf("Price: %.2f\n", medicines[i].price);
            return;
        }
    }

    // If the medicine is not found, print an error message
    printf("Error: Medicine not found.\n");
}

int main()
{
    // Add some medicines to the array
    addMedicine("Acetaminophen", "500mg", 10, 2.50);
    addMedicine("Ibuprofen", "200mg", 5, 3.25);
    addMedicine("Tylenol", "250mg", 7, 2.00);

    // Search for a medicine
    searchMedicine("Acetaminophen");

    return 0;
}