//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct {
    char name[20];
    float price;
} MenuItem;

void printMenu(MenuItem items[]) {
    printf("\n--- MENU ---\n");
    for (int i = 0; i < 10; i++) {
        printf("%d. %s $%.2f\n", i + 1, items[i].name, items[i].price);
    }
}

int main() {
    MenuItem menu[] = {{"Coffee", 1.50}, {"Tea", 1.20}, {"Sandwich", 3.50}, {"Burger", 4.50}, {"Salad", 2.50}, {"Soda", 1.00}, {"Juice", 2.00}, {"Cake", 2.50}, {"Muffin", 1.50}, {"Donut", 0.80}};
    int order[MAX_ITEMS];
    int numItems = 0;
    char itemName[MAX_ITEMS][20];
    float total = 0;

    printMenu(menu);

    while (1) {
        printf("\nEnter the number of the item you want to order, or -1 to finish: ");
        int choice;
        scanf("%d", &choice);

        if (choice == -1) {
            break;
        }

        if (choice > 0 && choice <= 10) {
            strcpy(itemName[numItems], menu[choice - 1].name);
            order[numItems] = choice - 1;
            numItems++;
            total += menu[choice - 1].price;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    printf("\n--- RECEIPT ---\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s $%.2f\n", itemName[i], menu[order[i]].price);
    }
    printf("Total: $%.2f\n", total);

    return 0;
}