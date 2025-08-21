//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: Dennis Ritchie
#include <stdio.h>

#define MAX_ITEMS 100

struct MenuItem {
    int id;
    char name[50];
    float price;
};

struct OrderItem {
    int itemId;
    int quantity;
};

void displayMenu(struct MenuItem menu[], int itemCount) {
    printf("\nCafe Menu:\n");
    printf("ID\tItem\t\tPrice\n");
    printf("--------------------------------\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d\t%s\t\t%.2f\n", menu[i].id, menu[i].name, menu[i].price);
    }
}

int takeOrder(struct OrderItem order[], struct MenuItem menu[], int itemCount) {
    int orderCount = 0;
    int choice;
    
    printf("Enter 0 to finish the order.\n");
    while (1) {
        printf("Select Item by ID: ");
        scanf("%d", &choice);
        if (choice == 0)
            break;
        
        // Validate selection
        int valid = 0;
        for (int i = 0; i < itemCount; i++) {
            if (menu[i].id == choice) {
                valid = 1;
                order[orderCount].itemId = choice;
                printf("Enter Quantity: ");
                scanf("%d", &order[orderCount].quantity);
                orderCount++;
                break;
            }
        }
        if (!valid) {
            printf("Invalid item ID. Please try again.\n");
        }
    }
    return orderCount;
}

float calculateTotal(struct OrderItem order[], struct MenuItem menu[], int orderCount) {
    float total = 0.0;
    for (int i = 0; i < orderCount; i++) {
        for (int j = 0; j < MAX_ITEMS; j++) {
            if (menu[j].id == order[i].itemId) {
                total += menu[j].price * order[i].quantity;
                break;
            }
        }
    }
    return total;
}

void printBill(struct OrderItem order[], struct MenuItem menu[], int orderCount, float total) {
    printf("\n\nBill Summary:\n");
    printf("ID\tItem\t\tQuantity\tPrice\n");
    printf("----------------------------------------------\n");
    for (int i = 0; i < orderCount; i++) {
        for (int j = 0; j < MAX_ITEMS; j++) {
            if (menu[j].id == order[i].itemId) {
                printf("%d\t%s\t\t%d\t\t%.2f\n", menu[j].id, menu[j].name, order[i].quantity, menu[j].price * order[i].quantity);
                break;
            }
        }
    }
    printf("----------------------------------------------\n");
    printf("Total Amount: %.2f\n", total);
}

int main() {
    struct MenuItem menu[MAX_ITEMS] = {
        {1, "Coffee", 2.50},
        {2, "Tea", 2.00},
        {3, "Sandwich", 5.00},
        {4, "Cake", 3.50},
        {5, "Juice", 3.00}
    };
    
    struct OrderItem order[MAX_ITEMS];
    int itemCount = 5;
    
    displayMenu(menu, itemCount);
    
    int orderCount = takeOrder(order, menu, itemCount);
    float total = calculateTotal(order, menu, orderCount);

    printBill(order, menu, orderCount, total);
    
    return 0;
}