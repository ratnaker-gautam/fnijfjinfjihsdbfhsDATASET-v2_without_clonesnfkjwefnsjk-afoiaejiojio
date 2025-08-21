//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct {
    char name[50];
    float price;
} MenuItem;

MenuItem menu[] = {
    {"Espresso", 2.50},
    {"Cappuccino", 3.50},
    {"Latte", 4.00},
    {"Black Coffee", 2.00},
    {"Tea", 1.50},
    {"Sandwich", 5.00},
    {"Cake", 3.00},
    {"Cookie", 1.00},
    {"Juice", 2.50},
    {"Water", 1.00}
};

void printMenu() {
    printf("===== Cafe Menu =====\n");
    for (int i = 0; i < sizeof(menu) / sizeof(MenuItem); i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("======================\n");
}

void printBill(char items[MAX_ITEMS][50], float prices[MAX_ITEMS], int count) {
    printf("\n===== Bill Receipt =====\n");
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        printf("%s - $%.2f\n", items[i], prices[i]);
        total += prices[i];
    }
    printf("=======================\n");
    printf("Total Amount: $%.2f\n", total);
    printf("=======================\n");
}

int main() {
    char choice;
    char orderedItems[MAX_ITEMS][50];
    float orderedPrices[MAX_ITEMS];
    int count = 0;

    printf("Welcome to the Cafe Billing System!\n");
    do {
        printMenu();
        printf("Please select an item by number (1-%d), or press 'x' to finish: ", sizeof(menu) / sizeof(MenuItem));
        choice = getchar();
        while(getchar() != '\n'); // Clear input buffer

        if (choice >= '1' && choice <= '0' + sizeof(menu) / sizeof(MenuItem)) {
            int itemIndex = choice - '1';
            strcpy(orderedItems[count], menu[itemIndex].name);
            orderedPrices[count] = menu[itemIndex].price;
            count++;
            printf("Added %s to your order.\n", menu[itemIndex].name);
        } else if (choice == 'x' || choice == 'X') {
            printf("Finalizing your order...\n");
        } else {
            printf("Invalid choice, please try again.\n");
        }
    } while (choice != 'x' && choice != 'X' && count < MAX_ITEMS);

    if (count > 0) {
        printBill(orderedItems, orderedPrices, count);
    } else {
        printf("No items selected. Thank you!\n");
    }

    return 0;
}