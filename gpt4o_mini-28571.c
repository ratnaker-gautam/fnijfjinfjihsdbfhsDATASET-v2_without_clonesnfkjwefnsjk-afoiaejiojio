//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 30
#define MAX_CUSTOMERS 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    char customerName[MAX_NAME_LENGTH];
    MenuItem orderedItems[MAX_ITEMS];
    int itemCount;
} Order;

MenuItem menu[MAX_ITEMS];
int menuItemCount = 0;

void addMenuItem(char *name, float price) {
    if (menuItemCount < MAX_ITEMS) {
        strcpy(menu[menuItemCount].name, name);
        menu[menuItemCount].price = price;
        menu[menuItemCount].quantity = 0; // Initialized to zero
        menuItemCount++;
    } else {
        printf("Menu is full. Cannot add more items.\n");
    }
}

void displayMenu() {
    printf("\nCafe Menu:\n");
    for (int i = 0; i < menuItemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

void takeOrder(Order *order) {
    order->itemCount = 0;
    printf("Enter customer name: ");
    scanf("%s", order->customerName);
    
    int itemIndex;
    printf("Select items by number (-1 to finish):\n");
    displayMenu();
    while (1) {
        printf("Enter item number: ");
        scanf("%d", &itemIndex);
        
        if (itemIndex == -1) break;
        
        if (itemIndex < 1 || itemIndex > menuItemCount) {
            printf("Invalid item number. Please try again.\n");
            continue;
        }
        
        int quantity;
        printf("Enter quantity for %s: ", menu[itemIndex - 1].name);
        scanf("%d", &quantity);
        
        if (quantity <= 0) {
            printf("Quantity must be greater than zero.\n");
            continue;
        }

        order->orderedItems[order->itemCount] = menu[itemIndex - 1];
        order->orderedItems[order->itemCount].quantity = quantity;
        order->itemCount++;
    }
}

float calculateTotal(Order *order) {
    float total = 0;
    for (int i = 0; i < order->itemCount; i++) {
        total += order->orderedItems[i].price * order->orderedItems[i].quantity;
    }
    return total;
}

void printBill(Order *order) {
    printf("\nBill for %s\n", order->customerName);
    printf("----------------------------\n");
    for (int i = 0; i < order->itemCount; i++) {
        printf("%s x%d = $%.2f\n", order->orderedItems[i].name,
               order->orderedItems[i].quantity,
               order->orderedItems[i].price * order->orderedItems[i].quantity);
    }
    printf("----------------------------\n");
    printf("Total Amount: $%.2f\n", calculateTotal(order));
    printf("----------------------------\n");
}

void saveOrder(Order *order) {
    FILE *file = fopen("orders.txt", "a");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    fprintf(file, "Customer: %s\n", order->customerName);
    for (int i = 0; i < order->itemCount; i++) {
        fprintf(file, "%s x%d = $%.2f\n", order->orderedItems[i].name,
                order->orderedItems[i].quantity,
                order->orderedItems[i].price * order->orderedItems[i].quantity);
    }
    fprintf(file, "Total Amount: $%.2f\n", calculateTotal(order));
    fprintf(file, "------------------------\n");
    fclose(file);
}

int main() {
    // Adding menu items for testing
    addMenuItem("Coffee", 2.50);
    addMenuItem("Tea", 2.00);
    addMenuItem("Sandwich", 5.00);
    addMenuItem("Salad", 4.50);

    Order orders[MAX_CUSTOMERS];
    int orderCount = 0;

    while (1) {
        printf("\nCafe Billing System\n");
        printf("1. Take Order\n");
        printf("2. Exit\n");
        printf("Choose an option: ");
        int choice;
        scanf("%d", &choice);
        if (choice == 1) {
            takeOrder(&orders[orderCount]);
            orderCount++;
            printBill(&orders[orderCount - 1]);
            saveOrder(&orders[orderCount - 1]);
        } else if (choice == 2) {
            exit(0);
        } else {
            printf("Invalid option. Please try again.\n");
        }
    }
    
    return 0;
}