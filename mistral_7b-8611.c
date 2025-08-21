//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH + 1];
    int stock;
} Item;

Item warehouse[MAX_ITEMS];

int main() {
    int i, choice, quantity;
    char name[MAX_NAME_LENGTH + 1];

    for (i = 0; i < MAX_ITEMS; i++) {
        strcpy(warehouse[i].name, "");
        warehouse[i].stock = 0;
    }

    while (1) {
        printf("\nWarehouse Management System\n");
        printf("1. Add item\n");
        printf("2. Remove item\n");
        printf("3. Display inventory\n");
        printf("4. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter item name: ");
                scanf("%s", name);
                for (i = 0; i < MAX_ITEMS; i++) {
                    if (strcmp(warehouse[i].name, name) == 0) {
                        printf("Item already exists.\n");
                        break;
                    }
                    if (i == MAX_ITEMS - 1) {
                        strcpy(warehouse[i].name, name);
                        printf("Enter stock quantity: ");
                        scanf("%d", &warehouse[i].stock);
                        break;
                    }
                }
                break;

            case 2:
                printf("Enter item name: ");
                scanf("%s", name);
                for (i = 0; i < MAX_ITEMS; i++) {
                    if (strcmp(warehouse[i].name, name) == 0) {
                        printf("Enter stock quantity to remove: ");
                        scanf("%d", &quantity);
                        warehouse[i].stock -= quantity;
                        break;
                    }
                }
                break;

            case 3:
                for (i = 0; i < MAX_ITEMS; i++) {
                    if (strlen(warehouse[i].name) > 0) {
                        printf("%s: %d\n", warehouse[i].name, warehouse[i].stock);
                    }
                }
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}