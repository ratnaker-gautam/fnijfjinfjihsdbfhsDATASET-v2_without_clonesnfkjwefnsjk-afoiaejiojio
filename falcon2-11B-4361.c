//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: curious
#include <stdio.h>
#include <string.h>

int main()
{
    // Create an array of products with their quantities
    char* products[] = { "Apple", "Banana", "Orange", "Grapes", "Strawberries" };
    int quantities[] = { 10, 5, 20, 15, 30 };

    // Create an array of warehouses with their capacities
    char* warehouses[] = { "A", "B", "C", "D", "E" };
    int capacities[] = { 50, 70, 80, 90, 100 };

    // Sort the products by their quantities
    int i, j;
    for (i = 0; i < 5; i++) {
        for (j = i + 1; j < 5; j++) {
            if (quantities[i] < quantities[j]) {
                char temp = products[i];
                products[i] = products[j];
                products[j] = temp;
                int temp2 = quantities[i];
                quantities[i] = quantities[j];
                quantities[j] = temp2;
            }
        }
    }

    // Find the warehouse with the most available space
    int max_capacity = 0;
    char max_warehouse = 'A';
    for (i = 0; i < 5; i++) {
        if (capacities[i] > max_capacity) {
            max_capacity = capacities[i];
            max_warehouse = warehouses[i];
        }
    }

    // Transfer products to the warehouse with the most available space
    for (i = 0; i < 5; i++) {
        if (strcmp(warehouses[i], max_warehouse) == 0) {
            for (j = 0; j < 5; j++) {
                if (strcmp(products[j], "Apple") == 0) {
                    quantities[j]--;
                    if (quantities[j] == 0) {
                        products[j] = '\0';
                    }
                }
            }
            printf("%s (%d products left)\n", products[0], quantities[0]);
        }
    }

    return 0;
}