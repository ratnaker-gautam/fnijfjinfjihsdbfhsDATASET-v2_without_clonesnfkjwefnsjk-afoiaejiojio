//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_ITEM_NAME_LENGTH 50

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
    int price;
} Item;

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
    int price;
} Warehouse;

void print_menu() {
    printf("\n");
    printf("1. Add item\n");
    printf("2. Remove item\n");
    printf("3. Update item quantity\n");
    printf("4. View all items\n");
    printf("5. Exit\n");
    printf("\n");
}

int main() {
    char choice;
    int i, j;
    Item items[MAX_WAREHOUSE_SIZE];
    Warehouse warehouse;

    strcpy(warehouse.name, "My Warehouse");
    warehouse.quantity = 0;
    warehouse.price = 0;

    while (1) {
        print_menu();
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                printf("Enter item name: ");
                scanf("%s", items[warehouse.quantity].name);
                printf("Enter item quantity: ");
                scanf("%d", &items[warehouse.quantity].quantity);
                printf("Enter item price: ");
                scanf("%d", &items[warehouse.quantity].price);
                warehouse.quantity++;
                break;
            case '2':
                printf("Enter item name to remove: ");
                scanf("%s", items[i].name);
                for (j = i; j < warehouse.quantity - 1; j++) {
                    strcpy(items[j].name, items[j + 1].name);
                    items[j].quantity = items[j + 1].quantity;
                    items[j].price = items[j + 1].price;
                }
                warehouse.quantity--;
                break;
            case '3':
                printf("Enter item name to update quantity: ");
                scanf("%s", items[i].name);
                printf("Enter new quantity: ");
                scanf("%d", &items[i].quantity);
                break;
            case '4':
                printf("Item name\tQuantity\tPrice\n");
                for (i = 0; i < warehouse.quantity; i++) {
                    printf("%s\t%d\t%d\n", items[i].name, items[i].quantity, items[i].price);
                }
                break;
            case '5':
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}