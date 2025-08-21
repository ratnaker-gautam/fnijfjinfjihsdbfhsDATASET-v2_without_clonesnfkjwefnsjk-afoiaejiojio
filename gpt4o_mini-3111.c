//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_LENGTH 50

struct MenuItem {
    char name[MAX_LENGTH];
    float price;
};

void displayMenu(struct MenuItem menu[], int itemCount) {
    printf("\n----------- Cafe Menu -----------\n");
    printf("No\tItem Name\tPrice\n");
    for(int i = 0; i < itemCount; i++) {
        printf("%d\t%s\t\t%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("----------------------------------\n");
}

float calculateTotal(int orderedItems[], int itemCount, struct MenuItem menu[]) {
    float total = 0.0;
    for(int i = 0; i < itemCount; i++) {
        total += menu[orderedItems[i]].price;
    }
    return total;
}

void inputOrder(int orderedItems[], int *itemCount, int maxItems) {
    printf("Enter the items you want to order (Enter -1 to finish):\n");
    for(int i = 0; i < maxItems; i++) {
        int choice;
        printf("Item %d: ", i + 1);
        scanf("%d", &choice);
        if(choice == -1) {
            break;
        } else {
            orderedItems[i] = choice - 1; // Store index (0 based)
            (*itemCount)++;
        }
    }
}

void printBill(int orderedItems[], int itemCount, struct MenuItem menu[]) {
    printf("\n----------- Bill Summary -----------\n");
    printf("No\tItem Name\tPrice\n");
    for(int i = 0; i < itemCount; i++) {
        printf("%d\t%s\t\t%.2f\n", i + 1, menu[orderedItems[i]].name, menu[orderedItems[i]].price);
    }
    printf("-------------------------------------\n");
}

int main() {
    struct MenuItem cafeMenu[MAX_ITEMS] = {
        {"Coffee", 2.50},
        {"Tea", 2.00},
        {"Sandwich", 3.50},
        {"Salad", 4.00},
        {"Cake", 2.75},
        {"Pasta", 5.00},
        {"Juice", 2.20},
        {"Water", 1.50}
    };

    int itemCount = 0;
    int orderedItems[MAX_ITEMS];
    char choice = 'y';

    printf("Welcome to the Cafe Billing System!\n");

    while (choice == 'y' || choice == 'Y') {
        displayMenu(cafeMenu, 8);
        inputOrder(orderedItems, &itemCount, MAX_ITEMS);
        float total = calculateTotal(orderedItems, itemCount, cafeMenu);
        printBill(orderedItems, itemCount, cafeMenu);
        printf("\nTotal Amount: %.2f\n", total);
        
        printf("Do you want to create another order? (y/n): ");
        getchar(); // To consume the newline character left by scanf
        scanf("%c", &choice);

        // Reset order for the next transaction
        itemCount = 0;
    }

    printf("Thank you for visiting the Cafe!\n");
    
    return 0;
}