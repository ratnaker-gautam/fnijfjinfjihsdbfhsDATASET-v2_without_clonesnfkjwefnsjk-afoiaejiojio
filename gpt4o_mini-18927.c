//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ORDERS 50

typedef struct {
    char name[30];
    float price;
} MenuItem;

typedef struct {
    int itemIndex;
    int quantity;
} OrderItem;

MenuItem menu[MAX_ITEMS];
OrderItem orders[MAX_ORDERS];
int menuCount = 0;
int orderCount = 0;

void addMenuItem(const char *name, float price) {
    if (menuCount < MAX_ITEMS) {
        strcpy(menu[menuCount].name, name);
        menu[menuCount].price = price;
        menuCount++;
    } else {
        printf("Menu is full! Can't add more items.\n");
    }
}

void displayMenu() {
    printf("\n\n=== Welcome to Our Cafe ===\n");
    printf("Menu Items:\n");
    for (int i = 0; i < menuCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("===========================\n");
}

void takeOrder() {
    char choice[3];
    
    while (1) {
        int itemIndex, quantity;
        displayMenu();
        printf("Enter item number to order (0 to finish): ");
        scanf("%s", choice);
        
        itemIndex = atoi(choice);
        if (itemIndex == 0) {
            break;
        }
        
        if (itemIndex < 1 || itemIndex > menuCount) {
            printf("Invalid item number! Please try again.\n");
            continue;
        }

        printf("Enter quantity: ");
        scanf("%d", &quantity);

        if (orderCount < MAX_ORDERS) {
            orders[orderCount].itemIndex = itemIndex - 1;
            orders[orderCount].quantity = quantity;
            orderCount++;
        } else {
            printf("Order list is full! Can't add more orders.\n");
        }
    }
}

void calculateBill() {
    float total = 0.0;
    printf("\n\n=== Your Bill ===\n");
    printf("Item\tQuantity\tSubtotal\n");
    
    for (int i = 0; i < orderCount; i++) {
        int itemIndex = orders[i].itemIndex;
        int quantity = orders[i].quantity;
        float subtotal = menu[itemIndex].price * quantity;
        total += subtotal;
        printf("%s\t%d\t\t$%.2f\n", menu[itemIndex].name, quantity, subtotal);
    }
    
    printf("===========================\n");
    printf("Total Bill: $%.2f\n", total);
    printf("===========================\n");
}

int main() {
    addMenuItem("Coffee", 2.50);
    addMenuItem("Tea", 1.75);
    addMenuItem("Sandwich", 5.00);
    addMenuItem("Cake", 4.50);
    
    printf("Cafe Billing System Initialized!\n");
    printf("Let's take your order!\n\n");
    
    takeOrder();
    
    if (orderCount > 0) {
        calculateBill();
    } else {
        printf("No items ordered. Come back again!\n");
    }

    return 0;
}