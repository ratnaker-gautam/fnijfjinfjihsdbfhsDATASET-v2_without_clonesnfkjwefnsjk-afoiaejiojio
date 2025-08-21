//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN + 1];
    int stock;
    float price;
} Item;

Item inventory[MAX_ITEMS];

void init_store() {
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        inventory[i].stock = 0;
        inventory[i].price = 0.0;
        strcpy(inventory[i].name, "Unknown Item");
    }
}

void add_item(char *name, int qty, float price) {
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (inventory[i].stock == 0) {
            strcpy(inventory[i].name, name);
            inventory[i].stock = qty;
            inventory[i].price = price;
            break;
        }
    }

    if (i == MAX_ITEMS) {
        printf("Error: Store is full.\n");
    }
}

void display_inventory() {
    int i;
    printf("\nCURRENT INVENTORY\n");
    for (i = 0; i < MAX_ITEMS; i++) {
        if (inventory[i].stock > 0) {
            printf("%d. %s - %d pcs @ %.2f$ each\n", i + 1, inventory[i].name, inventory[i].stock, inventory[i].price);
        }
    }
}

int main() {
    char cmd[20];
    int arg1, arg2, arg3;
    float arg4;
    char name[MAX_NAME_LEN + 1];
    init_store();

    printf("\nWelcome to Retro Medical Store Management System!\n");
    printf("Commands:\n");
    printf("  A <name> <qty> <price>\n");
    printf("  D\n");
    printf("  S\n");
    printf("  I\n");
    printf("  Q\n");

    while (1) {
        printf("\nRetro Medical Store > ");
        scanf("%s", cmd);

        switch (cmd[0]) {
            case 'A':
                sscanf(cmd, "A %s %d %f", name, &arg1, &arg3);
                add_item(name, arg1, arg3);
                inventory[arg1 - 1].price = arg3;
                break;

            case 'D':
                display_inventory();
                break;

            case 'S':
                scanf("%d", &arg1);
                if (inventory[arg1 - 1].stock > 0) {
                    inventory[arg1 - 1].stock--;
                    printf("Sold 1 %s.\n", inventory[arg1 - 1].name);
                } else {
                    printf("Error: Item %s is out of stock.\n", inventory[arg1 - 1].name);
                }
                break;

            case 'I':
                scanf("%s", name);
                for (int i = 0; i < MAX_ITEMS; i++) {
                    if (strcmp(name, inventory[i].name) == 0) {
                        printf("Item %s has %d pcs in stock.\n", name, inventory[i].stock);
                        break;
                    }
                }
                break;

            case 'Q':
                exit(0);

            default:
                printf("Invalid command.\n");
                break;
        }
    }

    return 0;
}