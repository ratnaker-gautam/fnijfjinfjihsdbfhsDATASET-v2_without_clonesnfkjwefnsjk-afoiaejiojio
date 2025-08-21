//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

typedef struct Item {
    int id;
    char name[50];
    int quantity;
} Item;

typedef struct Warehouse {
    Item items[100];
    int capacity;
} Warehouse;

int main() {
    Warehouse warehouse;
    int i, choice, id, quantity;

    // Initialize the warehouse
    warehouse.capacity = 100;
    for (i = 0; i < 100; i++) {
        warehouse.items[i].id = -1;
        strcpy(warehouse.items[i].name, "");
        warehouse.items[i].quantity = 0;
    }

    do {
        printf("1. Add item\n2. Remove item\n3. Update quantity\n4. List items\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter item ID: ");
                scanf("%d", &id);
                printf("Enter item name: ");
                scanf(" %s", warehouse.items[id].name);
                printf("Enter initial quantity: ");
                scanf("%d", &warehouse.items[id].quantity);
                break;
            case 2:
                printf("Enter item ID: ");
                scanf("%d", &id);
                printf("Remove item %d from warehouse? (y/n): ", id);
                char response;
                scanf(" %c", &response);
                if (response == 'y') {
                    for (i = id; i < 100; i++) {
                        warehouse.items[i].id = warehouse.items[i + 1].id;
                    }
                    warehouse.items[i].id = -1;
                    warehouse.items[i].quantity = 0;
                }
                break;
            case 3:
                printf("Enter item ID: ");
                scanf("%d", &id);
                printf("Enter new quantity: ");
                scanf("%d", &quantity);
                warehouse.items[id].quantity = quantity;
                break;
            case 4:
                for (i = 0; i < 100; i++) {
                    printf("%d: %s - %d\n", i, warehouse.items[i].name, warehouse.items[i].quantity);
                }
                break;
            case 5:
                printf("Thank you for using the warehouse management system!\n");
                break;
            default:
                printf("Invalid choice!\n");
                break;
        }
    } while (choice!= 5);

    return 0;
}