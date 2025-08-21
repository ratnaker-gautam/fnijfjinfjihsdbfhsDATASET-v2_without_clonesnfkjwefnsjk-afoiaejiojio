//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_WAREHOUSE 10

typedef struct {
    char itemName[50];
    int quantity;
    float price;
    time_t expirationDate;
} Item;

typedef struct {
    char warehouseName[50];
    Item items[MAX_ITEMS];
    int itemCount;
} Warehouse;

void addItem(Warehouse* warehouse);
void viewItems(Warehouse* warehouse);
void updateStock(Warehouse* warehouse);
void removeItem(Warehouse* warehouse);
void generateReport(Warehouse warehouses[], int warehouseCount);
void showMenu(Warehouse warehouses[], int warehouseCount);

int main() {
    Warehouse warehouses[MAX_WAREHOUSE];
    int warehouseCount = 0;
    strncpy(warehouses[warehouseCount++].warehouseName, "Galactic Depot 1", sizeof(warehouses[warehouseCount].warehouseName));

    int choice;
    do {
        showMenu(warehouses, warehouseCount);
        printf("Choose an option (1-5) or 0 to exit: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addItem(&warehouses[0]); // Adding to the first warehouse
                break;
            case 2:
                viewItems(&warehouses[0]);
                break;
            case 3:
                updateStock(&warehouses[0]);
                break;
            case 4:
                removeItem(&warehouses[0]);
                break;
            case 5:
                generateReport(warehouses, warehouseCount);
                break;
        }
    } while (choice != 0);

    return 0;
}

void addItem(Warehouse* warehouse) {
    if (warehouse->itemCount >= MAX_ITEMS) {
        printf("Warehouse is full! Cannot add more items.\n");
        return;
    }

    Item newItem;
    printf("Enter item name: ");
    scanf("%s", newItem.itemName);

    printf("Enter quantity: ");
    scanf("%d", &newItem.quantity);

    printf("Enter price: ");
    scanf("%f", &newItem.price);

    printf("Enter expiration date (YYYY-MM-DD): ");
    char date[11];
    scanf("%s", date);
    struct tm tm;
    strptime(date, "%Y-%m-%d", &tm);
    newItem.expirationDate = mktime(&tm);

    warehouse->items[warehouse->itemCount++] = newItem;
    printf("Item added to warehouse.\n");
}

void viewItems(Warehouse* warehouse) {
    printf("Items in %s:\n", warehouse->warehouseName);
    for (int i = 0; i < warehouse->itemCount; i++) {
        Item item = warehouse->items[i];
        char date[11];
        strftime(date, sizeof(date), "%Y-%m-%d", localtime(&item.expirationDate));
        printf("Item %d: %s | Quantity: %d | Price: %.2f | Expiration Date: %s\n",
               i + 1, item.itemName, item.quantity, item.price, date);
    }
}

void updateStock(Warehouse* warehouse) {
    char itemName[50];
    printf("Enter item name to update: ");
    scanf("%s", itemName);

    for (int i = 0; i < warehouse->itemCount; i++) {
        if (strcmp(warehouse->items[i].itemName, itemName) == 0) {
            printf("Current quantity: %d\n", warehouse->items[i].quantity);
            printf("Enter new quantity: ");
            scanf("%d", &warehouse->items[i].quantity);
            printf("Stock updated.\n");
            return;
        }
    }
    printf("Item not found.\n");
}

void removeItem(Warehouse* warehouse) {
    char itemName[50];
    printf("Enter item name to remove: ");
    scanf("%s", itemName);

    for (int i = 0; i < warehouse->itemCount; i++) {
        if (strcmp(warehouse->items[i].itemName, itemName) == 0) {
            for (int j = i; j < warehouse->itemCount - 1; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }
            warehouse->itemCount--;
            printf("Item removed from warehouse.\n");
            return;
        }
    }
    printf("Item not found.\n");
}

void generateReport(Warehouse warehouses[], int warehouseCount) {
    printf("\nWarehouse Inventory Report:\n");
    for (int i = 0; i < warehouseCount; i++) {
        printf("Warehouse: %s\n", warehouses[i].warehouseName);
        viewItems(&warehouses[i]);
    }
}

void showMenu(Warehouse warehouses[], int warehouseCount) {
    printf("\n--- Warehouse Management System ---\n");
    printf("1. Add Item\n");
    printf("2. View Items\n");
    printf("3. Update Stock\n");
    printf("4. Remove Item\n");
    printf("5. Generate Report\n");
}