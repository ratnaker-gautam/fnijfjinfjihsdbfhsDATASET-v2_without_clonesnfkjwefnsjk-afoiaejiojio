//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

MenuItem menu[MAX_ITEMS];
int itemCount = 0;

void displayMenu() {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f (Available: %d)\n", 
                i + 1, menu[i].name, menu[i].price, menu[i].quantity);
    }
}

void addItem(char *name, float price, int quantity) {
    strcpy(menu[itemCount].name, name);
    menu[itemCount].price = price;
    menu[itemCount].quantity = quantity;
    itemCount++;
}

float calculateTotal(int order[], int quantities[], int count) {
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        int itemIndex = order[i] - 1;
        if (itemIndex >= 0 && itemIndex < itemCount) {
            total += menu[itemIndex].price * quantities[i];
        }
    }
    return total;
}

void generateBill(int order[], int quantities[], int count) {
    printf("\n--- Bill Summary ---\n");
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        int itemIndex = order[i] - 1;
        if (itemIndex >= 0 && itemIndex < itemCount) {
            float itemTotal = menu[itemIndex].price * quantities[i];
            printf("%s x%d - $%.2f\n", menu[itemIndex].name, quantities[i], itemTotal);
            total += itemTotal;
        }
    }
    printf("Total Amount: $%.2f\n", total);
}

void takeOrder() {
    int order[MAX_ITEMS];
    int quantities[MAX_ITEMS];
    int count = 0;
    char choice;

    do {
        printf("\nSelect an item number to order: ");
        scanf("%d", &order[count]);
        printf("Enter quantity: ");
        scanf("%d", &quantities[count]);

        count++;

        printf("Do you want to add more items? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' && count < MAX_ITEMS);

    generateBill(order, quantities, count);
}

int main() {
    addItem("Coffee", 2.50, 20);
    addItem("Tea", 2.00, 15);
    addItem("Sandwich", 3.50, 10);
    addItem("Juice", 3.00, 5);
    addItem("Cake", 2.75, 8);

    while (1) {
        displayMenu();
        takeOrder();
        
        char moreOrders;
        printf("\nWould you like to make another order? (y/n): ");
        scanf(" %c", &moreOrders);
        if (moreOrders != 'y') break;
    }

    printf("\nThank you for visiting our cafe! Have a nice day!\n");
    return 0;
}