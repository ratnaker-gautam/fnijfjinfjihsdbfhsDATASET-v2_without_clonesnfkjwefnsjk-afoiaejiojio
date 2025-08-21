//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct Medicine
{
    char name[50];
    int quantity;
    float price;
} Medicine;

void display_medicine(Medicine *med)
{
    printf("Name: %s\n", med->name);
    printf("Quantity: %d\n", med->quantity);
    printf("Price: %.2f\n", med->price);
}

void update_quantity(Medicine *med, int new_quantity)
{
    med->quantity = new_quantity;
}

void update_price(Medicine *med, float new_price)
{
    med->price = new_price;
}

int main()
{
    Medicine medicines[MAX];
    int num_medicines = 0;

    // Create a new medicine
    Medicine new_medicine;
    strcpy(new_medicine.name, "Acetaminophen");
    new_medicine.quantity = 100;
    new_medicine.price = 5.00;

    // Add the new medicine to the list
    medicines[num_medicines++] = new_medicine;

    // Display the medicine information
    display_medicine(&medicines[0]);

    // Update the medicine quantity
    update_quantity(&medicines[0], 200);

    // Update the medicine price
    update_price(&medicines[0], 6.00);

    // Display the updated medicine information
    display_medicine(&medicines[0]);

    return 0;
}