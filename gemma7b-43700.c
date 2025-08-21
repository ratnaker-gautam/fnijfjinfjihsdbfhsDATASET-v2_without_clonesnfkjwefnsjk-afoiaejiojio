//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store medical store items
typedef struct item
{
    char name[50];
    int quantity;
    float price;
} item;

// Define a function to add an item to the store
void add_item(item *items, int *num_items)
{
    // Allocate memory for the new item
    items = (item *)realloc(items, (*num_items + 1) * sizeof(item));

    // Get the item name, quantity, and price
    printf("Enter item name: ");
    scanf("%s", items[*num_items].name);

    printf("Enter item quantity: ");
    scanf("%d", &items[*num_items].quantity);

    printf("Enter item price: ");
    scanf("%f", &items[*num_items].price);

    // Increment the number of items
    (*num_items)++;
}

// Define a function to remove an item from the store
void remove_item(item *items, int *num_items)
{
    // Get the item name
    char item_name[50];

    printf("Enter item name: ");
    scanf("%s", item_name);

    // Find the item to remove
    int i = 0;
    for (i = 0; i < *num_items; i++)
    {
        if (strcmp(items[i].name, item_name) == 0)
        {
            // Remove the item
            items[i] = items[*num_items - 1];
            (*num_items)--;
            break;
        }
    }

    // If the item was not found, print an error message
    if (i == *num_items)
    {
        printf("Item not found.\n");
    }
}

// Define a function to list all items in the store
void list_items(item *items, int num_items)
{
    // Print the items
    for (int i = 0; i < num_items; i++)
    {
        printf("%s, %d, %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main()
{
    // Create an array of items
    item *items = NULL;

    // Initialize the number of items to 0
    int num_items = 0;

    // Main loop
    while (1)
    {
        // Display the menu options
        printf("1. Add item\n");
        printf("2. Remove item\n");
        printf("3. List items\n");
        printf("Enter your choice: ");

        // Get the user's choice
        int choice = scanf("%d");

        // Switch statement to handle the user's choice
        switch (choice)
        {
            case 1:
                add_item(items, &num_items);
                break;
            case 2:
                remove_item(items, &num_items);
                break;
            case 3:
                list_items(items, num_items);
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }

        // Ask the user if they want to continue
        printf("Do you want to continue? (Y/N): ");

        // If the user does not want to continue, break out of the loop
        if (scanf("%c") == 'N')
        {
            break;
        }
    }

    // Free the memory allocated for the items
    free(items);

    return 0;
}