//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void inventory_manage()
{
    system("clear");
    printf("=================== Inventory Management System ===================\n");
    printf("1. View Inventory\n");
    printf("2. Add Item\n");
    printf("3. Remove Item\n");
    printf("4. Update Item\n");
    printf("Enter your choice: ");

    int choice = getchar();

    switch (choice)
    {
        case 1:
            view_inventory();
            break;
        case 2:
            add_item();
            break;
        case 3:
            remove_item();
            break;
        case 4:
            update_item();
            break;
        default:
            printf("Invalid input. Please try again.\n");
            inventory_manage();
    }
}

void view_inventory()
{
    system("clear");
    printf("Inventory List:\n");
    printf("------------------------\n");
    FILE *fp = fopen("inventory.txt", "r");
    char line[1024];
    while (fgets(line, 1024, fp) != NULL)
    {
        printf("%s\n", line);
    }
    fclose(fp);
    printf("------------------------\n");
    inventory_manage();
}

void add_item()
{
    system("clear");
    printf("Add Item:\n");
    printf("------------------------\n");
    printf("Enter item name: ");
    char item_name[256];
    scanf("%s", item_name);

    printf("Enter item quantity: ");
    int item_quantity = atoi(stdin);

    FILE *fp = fopen("inventory.txt", "a");
    fprintf(fp, "%s, %d\n", item_name, item_quantity);
    fclose(fp);

    printf("Item added successfully.\n");
    inventory_manage();
}

void remove_item()
{
    system("clear");
    printf("Remove Item:\n");
    printf("------------------------\n");
    printf("Enter item name: ");
    char item_name[256];
    scanf("%s", item_name);

    FILE *fp = fopen("inventory.txt", "r");
    FILE *fp_temp = fopen("temp.txt", "w");
    char line[1024];
    while (fgets(line, 1024, fp) != NULL)
    {
        if (strcmp(line, item_name) != 0)
        {
            fprintf(fp_temp, "%s\n", line);
        }
    }
    fclose(fp);
    fclose(fp_temp);

    remove("inventory.txt");
    rename("temp.txt", "inventory.txt");

    printf("Item removed successfully.\n");
    inventory_manage();
}

void update_item()
{
    system("clear");
    printf("Update Item:\n");
    printf("------------------------\n");
    printf("Enter item name: ");
    char item_name[256];
    scanf("%s", item_name);

    printf("Enter new item quantity: ");
    int new_quantity = atoi(stdin);

    FILE *fp = fopen("inventory.txt", "r");
    FILE *fp_temp = fopen("temp.txt", "w");
    char line[1024];
    while (fgets(line, 1024, fp) != NULL)
    {
        if (strcmp(line, item_name) == 0)
        {
            fprintf(fp_temp, "Item name: %s\nQuantity: %d\n", item_name, new_quantity);
        }
        else
        {
            fprintf(fp_temp, "%s\n", line);
        }
    }
    fclose(fp);
    fclose(fp_temp);

    remove("inventory.txt");
    rename("temp.txt", "inventory.txt");

    printf("Item updated successfully.\n");
    inventory_manage();
}

int main()
{
    inventory_manage();

    return 0;
}