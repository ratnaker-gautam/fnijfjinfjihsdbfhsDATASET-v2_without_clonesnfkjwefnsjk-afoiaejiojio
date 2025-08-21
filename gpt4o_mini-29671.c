//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

// Struct for Menu Item
typedef struct {
    char name[MAX_NAME_LEN];
    float price;
} MenuItem;

// Struct for Order
typedef struct {
    MenuItem item;
    int quantity;
} Order;

// Function Prototypes
void displayMenu(MenuItem menu[], int size);
void takeOrder(Order orders[], int* numOrders, MenuItem menu[], int menuSize);
float calculateTotal(Order orders[], int numOrders);
void printReceipt(Order orders[], int numOrders, float total);

int main() {
    MenuItem menu[] = {
        {"Coffee", 2.5},
        {"Tea", 2.0},
        {"Sandwich", 5.0},
        {"Pastry", 3.5},
        {"Ice Cream", 4.0}
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);
    Order orders[MAX_ITEMS];
    int numOrders = 0;
    char choice;

    do {
        printf("\nWelcome to the Cafe Billing System!\n");
        displayMenu(menu, menuSize);
        takeOrder(orders, &numOrders, menu, menuSize);
        
        float total = calculateTotal(orders, numOrders);
        printReceipt(orders, numOrders, total);

        printf("\nDo you want to make another order? (Y/N): ");
        scanf(" %c", &choice);
    } while (choice == 'Y' || choice == 'y');

    printf("Thank you for visiting our cafe!\n");
    return 0;
}

void displayMenu(MenuItem menu[], int size) {
    printf("\nMenu:\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

void takeOrder(Order orders[], int* numOrders, MenuItem menu[], int menuSize) {
    int itemIndex, quantity;

    printf("\nPlease enter the item number and quantity (e.g., 1 2): ");
    while (scanf("%d %d", &itemIndex, &quantity) == 2) {
        if (itemIndex > 0 && itemIndex <= menuSize && quantity > 0) {
            orders[*numOrders].item = menu[itemIndex - 1];
            orders[*numOrders].quantity = quantity;
            (*numOrders)++;
            printf("Added %d x %s to your order.\n", quantity, menu[itemIndex - 1].name);
        } else {
            printf("Invalid item number or quantity. Please try again.\n");
        }

        printf("Enter another item number and quantity or any other key to finish: ");
        char check = getchar();
        if (check != '\n') break;
    }
}

float calculateTotal(Order orders[], int numOrders) {
    float total = 0.0;
    for (int i = 0; i < numOrders; i++) {
        total += orders[i].item.price * orders[i].quantity;
    }
    return total;
}

void printReceipt(Order orders[], int numOrders, float total) {
    printf("\n------ Receipt ------\n");
    for (int i = 0; i < numOrders; i++) {
        printf("%d x %s - $%.2f\n", orders[i].quantity, 
               orders[i].item.name, 
               orders[i].item.price * orders[i].quantity);
    }
    printf("---------------------\n");
    printf("Total: $%.2f\n", total);
    printf("---------------------\n");
}