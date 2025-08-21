//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int itemCount;
} Café;

void initializeCafé(Café *cafe) {
    cafe->itemCount = 0;

    strcpy(cafe->items[cafe->itemCount].name, "Espresso");
    cafe->items[cafe->itemCount].price = 3.00;
    cafe->itemCount++;

    strcpy(cafe->items[cafe->itemCount].name, "Cappuccino");
    cafe->items[cafe->itemCount].price = 3.50;
    cafe->itemCount++;

    strcpy(cafe->items[cafe->itemCount].name, "Latte");
    cafe->items[cafe->itemCount].price = 4.00;
    cafe->itemCount++;

    strcpy(cafe->items[cafe->itemCount].name, "Mocha");
    cafe->items[cafe->itemCount].price = 4.50;
    cafe->itemCount++;

    strcpy(cafe->items[cafe->itemCount].name, "Tea");
    cafe->items[cafe->itemCount].price = 2.00;
    cafe->itemCount++;

    strcpy(cafe->items[cafe->itemCount].name, "Sandwich");
    cafe->items[cafe->itemCount].price = 5.00;
    cafe->itemCount++;

    strcpy(cafe->items[cafe->itemCount].name, "Cake");
    cafe->items[cafe->itemCount].price = 3.75;
    cafe->itemCount++;
}

void printMenu(Café cafe) {
    printf("\n*** Welcome to the C Café Menu ***\n");
    for (int i = 0; i < cafe.itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, cafe.items[i].name, cafe.items[i].price);
    }
    printf("***********************************\n");
}

float calculateTotal(float itemPrices[], int itemCount) {
    float total = 0;
    for (int i = 0; i < itemCount; i++) {
        total += itemPrices[i];
    }
    return total;
}

void placeOrder(Café cafe) {
    int choice, quantity;
    float itemPrices[MAX_ITEMS];
    int itemCount = 0;

    printf("\nPlease place your order by selecting a menu item number (0 to finish): \n");
    while (1) {
        printMenu(cafe);
        printf("Enter your choice (1-%d) or 0 to finish: ", cafe.itemCount);
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > cafe.itemCount) {
            printf("Invalid choice! Please try again.\n");
            continue;
        }

        printf("You selected: %s ($%.2f)\n", cafe.items[choice-1].name, cafe.items[choice-1].price);
        printf("Enter the quantity: ");
        scanf("%d", &quantity);
        
        float itemTotal = cafe.items[choice - 1].price * quantity;
        itemPrices[itemCount++] = itemTotal;
        printf("Added %d x %s - Total: $%.2f\n", quantity, cafe.items[choice-1].name, itemTotal);
    }

    float total = calculateTotal(itemPrices, itemCount);
    printf("\nYour total bill is: $%.2f\n", total);
    printf("Thank you for your order!\n");
}

int main() {
    Café cafe;

    // Initialize the café
    initializeCafé(&cafe);
    printf("** C Café Billing System **\n");

    // Start taking orders
    placeOrder(cafe);

    return 0;
}