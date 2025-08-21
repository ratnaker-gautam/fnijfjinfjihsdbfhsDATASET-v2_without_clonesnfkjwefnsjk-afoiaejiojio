//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_NAME_LEN 50

struct FoodItem {
    char name[MAX_NAME_LEN];
    float price;
};

struct Order {
    struct FoodItem items[MAX_ITEMS];
    int quantities[MAX_ITEMS];
    int itemCount;
};

void displayMenu(struct FoodItem *menu, int size) {
    printf("=== Post-Apocalyptic Cafe Menu ===\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

void takeOrder(struct Order *order, struct FoodItem *menu, int menuSize) {
    int choice, qty;
    printf("Enter the number of items you want to order (max %d): ", MAX_ITEMS);
    scanf("%d", &order->itemCount);
    order->itemCount = order->itemCount > MAX_ITEMS ? MAX_ITEMS : order->itemCount;

    for (int i = 0; i < order->itemCount; i++) {
        printf("Select item %d (1 to %d): ", i + 1, menuSize);
        scanf("%d", &choice);
        choice--; // adjust for 0-index
        if (choice < 0 || choice >= menuSize) {
            printf("Invalid choice, please try again.\n");
            i--; // decrement to repeat this item input
            continue;
        }

        printf("Enter quantity for %s: ", menu[choice].name);
        scanf("%d", &qty);
        order->items[i] = menu[choice];
        order->quantities[i] = qty;
    }
}

float calculateTotal(struct Order *order) {
    float total = 0.0;
    for (int i = 0; i < order->itemCount; i++) {
        total += order->items[i].price * order->quantities[i];
    }
    return total;
}

void printReceipt(struct Order *order) {
    printf("\n=== Order Receipt ===\n");
    for (int i = 0; i < order->itemCount; i++) {
        printf("%s x%d - $%.2f\n", order->items[i].name, order->quantities[i], order->items[i].price * order->quantities[i]);
    }
    float total = calculateTotal(order);
    printf("Total: $%.2f\n", total);
    printf("=====================\n");
}

int main() {
    struct FoodItem menu[] = {
        {"Canned Beans", 2.99},
        {"Dried Rations", 5.49},
        {"Survival Nuts", 3.89},
        {"MRE Meal", 7.99},
        {"Rad-Away Drink", 2.49},
        {"Jerky Stash", 6.29},
        {"Wild Mushroom Soup", 4.19},
        {"Torchlight Coffee", 1.99},
        {"Powdered Eggs", 4.99},
        {"Cigarettes (Post-Apoc)", 11.99}
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);

    struct Order order;
    order.itemCount = 0;

    displayMenu(menu, menuSize);
    takeOrder(&order, menu, menuSize);
    printReceipt(&order);

    return 0;
}