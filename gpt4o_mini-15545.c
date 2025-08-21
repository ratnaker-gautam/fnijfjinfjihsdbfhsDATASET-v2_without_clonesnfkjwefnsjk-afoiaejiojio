//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: single-threaded
#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 100

// Struct to hold menu item details
typedef struct {
    char name[50];
    float price;
} MenuItem;

// Struct to hold the order details
typedef struct {
    int itemIndex;
    int quantity;
} Order;

// Function prototypes
void displayMenu(MenuItem menu[], int itemCount);
void takeOrder(MenuItem menu[], Order orders[], int *orderCount);
void calculateBill(MenuItem menu[], Order orders[], int orderCount);

int main() {
    MenuItem menu[MAX_ITEMS] = {
        {"Coffee", 2.50},
        {"Tea", 1.75},
        {"Sandwich", 3.50},
        {"Cake", 4.00},
        {"Juice", 2.00}
    };

    int itemCount = 5; // Number of items in the menu
    Order orders[MAX_ITEMS];
    int orderCount = 0;
    
    int choice;
    
    printf("Welcome to the Cafe Billing System!\n");
    
    do {
        printf("\nMenu:\n");
        displayMenu(menu, itemCount);
        
        printf("\nOptions:\n1. Order Items\n2. Generate Bill\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                takeOrder(menu, orders, &orderCount);
                break;
            case 2:
                calculateBill(menu, orders, orderCount);
                break;
            case 3:
                printf("Thank you for visiting! Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 3);
    
    return 0;
}

void displayMenu(MenuItem menu[], int itemCount) {
    printf("Item No.\tItem Name\tPrice\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d\t\t%s\t\t$%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

void takeOrder(MenuItem menu[], Order orders[], int *orderCount) {
    int itemNo, quantity;
    
    printf("Enter the item number you want to order (0 to finish): ");
    while (1) {
        scanf("%d", &itemNo);
        if (itemNo == 0) break; // Finish order
        if (itemNo < 1 || itemNo > MAX_ITEMS) {
            printf("Invalid item number! Please try again: ");
            continue;
        }
        
        printf("Enter quantity for %s: ", menu[itemNo - 1].name);
        scanf("%d", &quantity);
        
        orders[*orderCount].itemIndex = itemNo - 1;
        orders[*orderCount].quantity = quantity;
        (*orderCount)++;
        
        printf("Order added for %s (Quantity: %d)\n", menu[itemNo - 1].name, quantity);
        printf("Enter another item number (0 to finish): ");
    }
}

void calculateBill(MenuItem menu[], Order orders[], int orderCount) {
    float total = 0.0;
    
    printf("\nBill Summary:\n");
    printf("Item Name\tQuantity\tPrice\n");
    for (int i = 0; i < orderCount; i++) {
        int index = orders[i].itemIndex;
        float itemTotal = orders[i].quantity * menu[index].price;
        printf("%s\t\t%d\t\t$%.2f\n", menu[index].name, orders[i].quantity, itemTotal);
        total += itemTotal;
    }
    
    printf("Total Bill: $%.2f\n", total);
}