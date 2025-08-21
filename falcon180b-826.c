//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
} item;

int main() {
    int num_items, i;
    item menu[MAX_ITEMS];
    float total = 0.0;
    char order[MAX_NAME_LEN];

    printf("Welcome to the Cafe Billing System!\n");

    // Initialize menu items
    strcpy(menu[0].name, "Coffee");
    menu[0].price = 2.50;

    strcpy(menu[1].name, "Tea");
    menu[1].price = 1.75;

    strcpy(menu[2].name, "Cake");
    menu[2].price = 3.99;

    // Display menu
    printf("\nMENU:\n");
    for (i = 0; i < MAX_ITEMS; i++) {
        if (menu[i].name[0]!= '\0') {
            printf("%d. %s - $%.2f\n", i+1, menu[i].name, menu[i].price);
        }
    }

    // Get number of items ordered
    printf("\nHow many items would you like to order? ");
    scanf("%d", &num_items);

    // Process order
    for (i = 0; i < num_items; i++) {
        printf("\nEnter item %d: ", i+1);
        scanf("%s", order);

        // Search for item in menu
        int found = 0;
        for (int j = 0; j < MAX_ITEMS; j++) {
            if (strcmp(menu[j].name, order) == 0) {
                total += menu[j].price;
                found = 1;
                break;
            }
        }

        if (!found) {
            printf("\nItem not found.\n");
        }
    }

    // Display total and ask for payment
    printf("\nTotal: $%.2f\n", total);
    printf("Would you like to pay now? (y/n) ");
    char choice;
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        printf("\nPayment received. Thank you for your business!\n");
    } else {
        printf("\nPayment not received.\n");
    }

    return 0;
}