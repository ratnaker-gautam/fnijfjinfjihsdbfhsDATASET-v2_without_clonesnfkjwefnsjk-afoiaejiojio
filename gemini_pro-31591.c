//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// MENU ITEMS
#define ITEM_COFFEE 1
#define ITEM_TEA 2
#define ITEM_CAKE 3
#define ITEM_CROISSANT 4

// PRICES
#define PRICE_COFFEE 2.00
#define PRICE_TEA 1.50
#define PRICE_CAKE 3.00
#define PRICE_CROISSANT 2.50

// MAX ITEMS
#define MAX_ITEMS 10

// BILL STRUCTURE
typedef struct Bill {
    int items[MAX_ITEMS];
    int quantities[MAX_ITEMS];
    double prices[MAX_ITEMS];
    double total;
} Bill;

// MAIN FUNCTION
int main() {
    // VARIABLES
    char choice;
    int i, j, k;
    Bill bill;
    double total = 0.0;

    // INITIALIZE BILL
    for (i = 0; i < MAX_ITEMS; i++) {
        bill.items[i] = 0;
        bill.quantities[i] = 0;
        bill.prices[i] = 0.0;
    }

    // MAIN LOOP
    do {
        // MENU
        printf("\n***** CAFE BILLING SYSTEM *****\n");
        printf("1. Add Item\n");
        printf("2. Remove Item\n");
        printf("3. Print Bill\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf(" %c", &choice);

        // CHOICE HANDLING
        switch (choice) {
            case '1':
                // ADD ITEM
                printf("\n***** ADD ITEM *****\n");
                printf("Enter item number: ");
                scanf("%d", &i);
                printf("Enter quantity: ");
                scanf("%d", &j);
                switch (i) {
                    case ITEM_COFFEE:
                        bill.items[i] = ITEM_COFFEE;
                        bill.quantities[i] = j;
                        bill.prices[i] = PRICE_COFFEE;
                        total += PRICE_COFFEE * j;
                        break;
                    case ITEM_TEA:
                        bill.items[i] = ITEM_TEA;
                        bill.quantities[i] = j;
                        bill.prices[i] = PRICE_TEA;
                        total += PRICE_TEA * j;
                        break;
                    case ITEM_CAKE:
                        bill.items[i] = ITEM_CAKE;
                        bill.quantities[i] = j;
                        bill.prices[i] = PRICE_CAKE;
                        total += PRICE_CAKE * j;
                        break;
                    case ITEM_CROISSANT:
                        bill.items[i] = ITEM_CROISSANT;
                        bill.quantities[i] = j;
                        bill.prices[i] = PRICE_CROISSANT;
                        total += PRICE_CROISSANT * j;
                        break;
                    default:
                        printf("Invalid item number\n");
                }
                break;
            case '2':
                // REMOVE ITEM
                printf("\n***** REMOVE ITEM *****\n");
                printf("Enter item number: ");
                scanf("%d", &i);
                for (j = i; j < MAX_ITEMS - 1; j++) {
                    bill.items[j] = bill.items[j + 1];
                    bill.quantities[j] = bill.quantities[j + 1];
                    bill.prices[j] = bill.prices[j + 1];
                }
                bill.items[MAX_ITEMS - 1] = 0;
                bill.quantities[MAX_ITEMS - 1] = 0;
                bill.prices[MAX_ITEMS - 1] = 0.0;
                break;
            case '3':
                // PRINT BILL
                printf("\n***** BILL *****\n");
                printf("Item\tQty\tPrice\n");
                for (i = 0; i < MAX_ITEMS; i++) {
                    if (bill.items[i] != 0) {
                        printf("%d\t%d\t%.2f\n", bill.items[i], bill.quantities[i], bill.prices[i]);
                    }
                }
                printf("Total:\t%.2f\n", total);
                break;
            case '4':
                // EXIT
                printf("\nExiting...");
                exit(0);
            default:
                // INVALID CHOICE
                printf("Invalid choice\n");
        }
    } while (choice != '4');

    return 0;
}