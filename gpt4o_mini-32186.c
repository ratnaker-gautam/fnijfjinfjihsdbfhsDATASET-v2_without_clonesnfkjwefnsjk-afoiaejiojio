//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct {
    char name[50];
    float price;
    int quantity;
} Item;

void displayMenu(Item items[], int count) {
    printf("Cafe Menu:\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, items[i].name, items[i].price);
    }
    printf("---------------------------------------------------\n");
}

float calculateTotal(Item items[], int selectedItems[], int quantities[], int count) {
    float total = 0;
    for (int i = 0; i < count; i++) {
        if (selectedItems[i] != -1) {
            total += items[selectedItems[i]].price * quantities[i];
        }
    }
    return total;
}

void printBill(Item items[], int selectedItems[], int quantities[], int count, float total) {
    printf("\nYour Bill:\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        if (selectedItems[i] != -1) {
            printf("%s x %d - $%.2f\n", items[selectedItems[i]].name, quantities[i], items[selectedItems[i]].price * quantities[i]);
        }
    }
    printf("---------------------------------------------------\n");
    printf("Total Amount: $%.2f\n", total);
}

int main() {
    Item items[MAX_ITEMS] = {
        {"Coffee", 2.50, 0},
        {"Tea", 2.00, 0},
        {"Sandwich", 5.00, 0},
        {"Salad", 4.00, 0},
        {"Juice", 3.50, 0},
        {"Cake", 3.00, 0},
        {"Brownie", 2.50, 0},
        {"Water", 1.00, 0},
        {"Soda", 1.50, 0},
        {"Pasta", 6.00, 0}
    };
    
    int selectedItems[MAX_ITEMS] = {-1}; // stores selected items index
    int quantities[MAX_ITEMS] = {0}; // stores the quantity for selected items
    int choice, count = 0;

    while (1) {
        displayMenu(items, MAX_ITEMS);
        
        printf("Select an item (1-%d) or 0 to finish: ", MAX_ITEMS);
        scanf("%d", &choice);
        
        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > MAX_ITEMS) {
            printf("Invalid choice! Please choose again.\n");
            continue;
        }

        if (count >= MAX_ITEMS) {
            printf("You have reached the maximum number of selected items!\n");
            continue;
        }

        // Save selected item
        selectedItems[count] = choice - 1; // store selected item index
        printf("Enter quantity for %s: ", items[selectedItems[count]].name);
        scanf("%d", &quantities[count]);
        count++;
    }

    float total = calculateTotal(items, selectedItems, quantities, count);
    printBill(items, selectedItems, quantities, count, total);

    return 0;
}