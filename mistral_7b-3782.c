//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int stock;
    float price;
} Item;

Item inventory[MAX_ITEMS];

void print_menu() {
    printf("\n***** C MEDICAL STORE MANAGEMENT SYSTEM *****\n");
    printf("1. Add New Item\n");
    printf("2. Update Stock\n");
    printf("3. Display Inventory\n");
    printf("4. Exit\n");
}

void add_item(int index) {
    printf("Enter name of item: ");
    scanf("%s", inventory[index].name);

    printf("Enter initial stock: ");
    scanf("%d", &inventory[index].stock);

    printf("Enter price: ");
    scanf("%f", &inventory[index].price);

    printf("Item added successfully!\n");
}

void update_stock(int index) {
    int new_stock;

    printf("Enter new stock level for %s: ", inventory[index].name);
    scanf("%d", &new_stock);

    inventory[index].stock = new_stock;

    printf("Stock updated successfully!\n");
}

void display_inventory() {
    int i;

    printf("\nNAME\tSTOCK\tPRICE\n");

    for(i = 0; i < MAX_ITEMS; i++) {
        if(inventory[i].stock > 0) {
            printf("%s\t%d\t%.2f\n", inventory[i].name, inventory[i].stock, inventory[i].price);
        }
    }
}

int main() {
    int choice, index;

    for(index = 0; index < MAX_ITEMS; index++) {
        inventory[index].stock = 0;
    }

    while(1) {
        print_menu();
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter index: ");
                scanf("%d", &index);
                add_item(index);
                break;
            case 2:
                printf("Enter index: ");
                scanf("%d", &index);
                update_stock(index);
                break;
            case 3:
                display_inventory();
                break;
            case 4:
                exit(0);
                break;
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}