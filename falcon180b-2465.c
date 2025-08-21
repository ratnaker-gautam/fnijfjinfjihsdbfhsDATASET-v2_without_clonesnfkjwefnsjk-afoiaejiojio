//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    double price;
} Item;

void addItem(Item items[], int numItems) {
    printf("Enter item name: ");
    scanf("%s", items[numItems].name);
    printf("Enter item quantity: ");
    scanf("%d", &items[numItems].quantity);
    printf("Enter item price: ");
    scanf("%lf", &items[numItems].price);
    numItems++;
}

void displayItems(Item items[], int numItems) {
    printf("\nItem List:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%d. %s - %d units - $%.2lf\n", i+1, items[i].name, items[i].quantity, items[i].price);
    }
}

void searchItem(Item items[], int numItems, char searchName[]) {
    int found = 0;
    printf("\nSearch Results:\n");
    for (int i = 0; i < numItems; i++) {
        if (strcmp(items[i].name, searchName) == 0) {
            printf("%s - %d units - $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
            found = 1;
        }
    }
    if (found == 0) {
        printf("Item not found.\n");
    }
}

int main() {
    Item items[MAX_ITEMS];
    int numItems = 0;

    while (numItems < MAX_ITEMS) {
        printf("\nEnter 1 to add an item, 2 to display items, 3 to search for an item, or 0 to exit: ");
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                addItem(items, numItems);
                break;
            case 2:
                displayItems(items, numItems);
                break;
            case 3:
                char searchName[MAX_NAME_LEN];
                printf("Enter item name to search for: ");
                scanf("%s", searchName);
                searchItem(items, numItems, searchName);
                break;
            case 0:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}