//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX];

void updateInventory() {
    FILE *fp;
    fp = fopen("inventory.txt", "w");
    fprintf(fp, "Items:\n");
    for (int i = 0; i < MAX; i++) {
        if (items[i].quantity > 0) {
            fprintf(fp, "%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
    fclose(fp);
}

void addInventory(char *name, int quantity, float price) {
    for (int i = 0; i < MAX; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            updateInventory();
            return;
        }
    }
    printf("Inventory full.\n");
}

void removeInventory(char *name) {
    for (int i = 0; i < MAX; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity--;
            updateInventory();
            return;
        }
    }
    printf("Item not found.\n");
}

int main() {
    addInventory("Apple", 10, 1.2);
    addInventory("Banana", 5, 1.5);
    removeInventory("Apple");
    addInventory("Orange", 7, 1.8);
    updateInventory();

    return 0;
}