//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Declare variables
    char warehouse_name[20];
    int item_id;
    char item_name[50];
    int quantity;
    float price;

    // Get warehouse name from the user
    printf("Enter warehouse name: ");
    scanf("%s", warehouse_name);

    // Create a loop to get item details
    while (1)
    {
        // Get item ID
        printf("Enter item ID: ");
        scanf("%d", &item_id);

        // Check if item ID is valid
        if (item_id <= 0)
        {
            printf("Invalid item ID.\n");
            continue;
        }

        // Get item name
        printf("Enter item name: ");
        scanf("%s", item_name);

        // Get item quantity
        printf("Enter item quantity: ");
        scanf("%d", &quantity);

        // Get item price
        printf("Enter item price: ");
        scanf("%f", &price);

        // Add item to the warehouse
        add_item(warehouse_name, item_id, item_name, quantity, price);

        // Break out of the loop
        break;
    }

    // Print a list of items in the warehouse
    print_items(warehouse_name);

    return 0;
}

void add_item(char *warehouse_name, int item_id, char *item_name, int quantity, float price)
{
    // Open the warehouse file
    FILE *fp = fopen(warehouse_name, "a");

    // Write the item details to the file
    fprintf(fp, "%d, %s, %d, %.2f\n", item_id, item_name, quantity, price);

    // Close the warehouse file
    fclose(fp);
}

void print_items(char *warehouse_name)
{
    // Open the warehouse file
    FILE *fp = fopen(warehouse_name, "r");

    // Read the item details from the file
    char line[100];
    while (fgets(line, 100, fp) != NULL)
    {
        // Print the item details
        printf("%s", line);
    }

    // Close the warehouse file
    fclose(fp);
}