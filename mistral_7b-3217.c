//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 10

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} Bill;

void print_menu() {
    printf("\n--- MENU ---\n");
    printf("1. Coffee\tPrice: $1.50\n");
    printf("2. Tea\t\tPrice: $1.20\n");
    printf("3. Sandwich\tPrice: $3.50\n");
    printf("4. Cake\tPrice: $2.50\n");
    printf("5. Soda\tPrice: $1.00\n");
}

int main() {
    Bill my_bill;
    int choice;
    Item new_item;

    my_bill.num_items = 0;

    while (1) {
        print_menu();
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (my_bill.num_items >= MAX_ITEMS) {
                    printf("Your bill is full.\n");
                    break;
                }
                strcpy(new_item.name, "Coffee");
                new_item.quantity = 1;
                new_item.price = 1.50;
                my_bill.items[my_bill.num_items++] = new_item;
                break;
            // Add other items here
            case 5:
                printf("Thanks for visiting our cafe! Your bill is:\n");
                print_bill(&my_bill);
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void print_bill(Bill *bill) {
    float total = 0;

    printf("\n--- BILL ---\n");
    for (int i = 0; i < bill->num_items; i++) {
        printf("%s x %d: $%.2f\n", bill->items[i].name, bill->items[i].quantity, bill->items[i].price);
        total += bill->items[i].quantity * bill->items[i].price;
    }
    printf("\nTotal: $%.2f", total);
}