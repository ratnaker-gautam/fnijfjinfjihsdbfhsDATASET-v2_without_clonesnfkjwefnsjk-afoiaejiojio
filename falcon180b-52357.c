//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: random
#include <stdio.h>
#include <stdlib.h>

struct menu_item {
    char name[50];
    float price;
};

struct customer {
    char name[50];
    int order_count;
    struct menu_item *order_history[10];
};

void print_menu() {
    printf("Welcome to the Cafe!\n");
    printf("--------------------\n");
    printf("1. Coffee - $3.00\n");
    printf("2. Tea - $2.50\n");
    printf("3. Sandwich - $5.00\n");
    printf("4. Salad - $7.00\n");
    printf("5. Cake - $4.50\n");
    printf("--------------------\n");
}

void place_order(struct customer *customer) {
    printf("Enter your order:\n");
    scanf("%s", customer->order_history[customer->order_count]->name);
    printf("Enter the price of %s:\n", customer->order_history[customer->order_count]->name);
    scanf("%f", &customer->order_history[customer->order_count]->price);
    customer->order_count++;
}

void print_bill(struct customer *customer) {
    printf("Name: %s\n", customer->name);
    printf("Order Count: %d\n", customer->order_count);
    printf("--------------------\n");
    for (int i = 0; i < customer->order_count; i++) {
        printf("%s - $%.2f\n", customer->order_history[i]->name, customer->order_history[i]->price);
    }
    printf("Total Bill: $%.2f\n", customer->order_count * 5.0);
}

int main() {
    struct customer customer;
    strcpy(customer.name, "John Doe");
    customer.order_count = 0;

    int choice;
    while (1) {
        print_menu();
        printf("Enter your choice:\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            place_order(&customer);
            break;
        case 2:
            place_order(&customer);
            break;
        case 3:
            place_order(&customer);
            break;
        case 4:
            place_order(&customer);
            break;
        case 5:
            place_order(&customer);
            break;
        default:
            printf("Invalid choice!\n");
            exit(0);
        }
    }

    print_bill(&customer);

    return 0;
}