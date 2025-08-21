//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

struct menuItem {
    char name[50];
    float price;
};

struct order {
    int itemCount;
    struct menuItem items[10];
};

void displayMenu(struct menuItem menuItems[], int itemCount) {
    printf("\nMenu:\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menuItems[i].name, menuItems[i].price);
    }
}

void addItemToOrder(struct order *order, struct menuItem menuItems[], int itemCount) {
    int itemIndex = 0;
    printf("\nEnter item number: ");
    scanf("%d", &itemIndex);

    struct menuItem item = menuItems[itemIndex - 1];
    strcpy(order->items[order->itemCount].name, item.name);
    order->items[order->itemCount].price = item.price;
    order->itemCount++;
}

void displayOrder(struct order order) {
    printf("\nOrder:\n");
    for (int i = 0; i < order.itemCount; i++) {
        printf("%s - $%.2f\n", order.items[i].name, order.items[i].price);
    }
}

float calculateTotal(struct order order) {
    float total = 0;
    for (int i = 0; i < order.itemCount; i++) {
        total += order.items[i].price;
    }
    return total;
}

int main() {
    struct menuItem menuItems[] = {{"Coffee", 3.50}, {"Tea", 2.50}, {"Cake", 4.50}};
    int itemCount = sizeof(menuItems) / sizeof(menuItems[0]);

    struct order order = {0};

    displayMenu(menuItems, itemCount);

    while (1) {
        printf("\nEnter 1 to add item, 2 to display order, 3 to calculate total, 0 to exit: ");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            addItemToOrder(&order, menuItems, itemCount);
            break;
        case 2:
            displayOrder(order);
            break;
        case 3:
            float total = calculateTotal(order);
            printf("\nTotal: $%.2f\n", total);
            break;
        case 0:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}