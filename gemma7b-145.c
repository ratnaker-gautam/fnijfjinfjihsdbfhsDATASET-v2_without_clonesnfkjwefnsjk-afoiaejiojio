//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

void manage_medstore()
{
    system("clear");
    printf("-------------------------\n");
    printf("WELCOME TO MEDSTORE MANAGEMENT SYSTEM\n");
    printf("-------------------------\n");

    int choice;
    printf("Please select an option:\n");
    printf("1. View Inventory\n");
    printf("2. Add Item\n");
    printf("3. Update Item\n");
    printf("4. Delete Item\n");
    printf("5. Search Item\n");

    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            view_inventory();
            break;
        case 2:
            add_item();
            break;
        case 3:
            update_item();
            break;
        case 4:
            delete_item();
            break;
        case 5:
            search_item();
            break;
        default:
            printf("Invalid choice.\n");
    }

    manage_medstore();
}

void view_inventory()
{
    system("clear");
    printf("-------------------------\n");
    printf("INVENTORY LIST\n");
    printf("-------------------------\n");

    // Display inventory items
    printf("Item Name: %s\n", "Acetaminophen");
    printf("Quantity: %d\n", 100);
    printf("Price: $%f\n", 2.50);

    printf("Item Name: %s\n", "Ibuprofen");
    printf("Quantity: %d\n", 50);
    printf("Price: $%f\n", 3.00);

    printf("Item Name: %s\n", "Tylenol");
    printf("Quantity: %d\n", 20);
    printf("Price: $%f\n", 2.00);

    manage_medstore();
}

void add_item()
{
    system("clear");
    printf("-------------------------\n");
    printf("ADD ITEM\n");
    printf("-------------------------\n");

    char item_name[20];
    int quantity;
    float price;

    printf("Enter item name: ");
    scanf("%s", item_name);

    printf("Enter quantity: ");
    scanf("%d", &quantity);

    printf("Enter price: ");
    scanf("%f", &price);

    // Add item to inventory
    // ...

    manage_medstore();
}

void update_item()
{
    system("clear");
    printf("-------------------------\n");
    printf("UPDATE ITEM\n");
    printf("-------------------------\n");

    char item_name[20];
    int quantity;
    float price;

    printf("Enter item name: ");
    scanf("%s", item_name);

    printf("Enter new quantity: ");
    scanf("%d", &quantity);

    printf("Enter new price: ");
    scanf("%f", &price);

    // Update item in inventory
    // ...

    manage_medstore();
}

void delete_item()
{
    system("clear");
    printf("-------------------------\n");
    printf("DELETE ITEM\n");
    printf("-------------------------\n");

    char item_name[20];

    printf("Enter item name: ");
    scanf("%s", item_name);

    // Delete item from inventory
    // ...

    manage_medstore();
}

void search_item()
{
    system("clear");
    printf("-------------------------\n");
    printf("SEARCH ITEM\n");
    printf("-------------------------\n");

    char item_name[20];

    printf("Enter item name: ");
    scanf("%s", item_name);

    // Search for item in inventory
    // ...

    manage_medstore();
}

int main()
{
    manage_medstore();

    return 0;
}