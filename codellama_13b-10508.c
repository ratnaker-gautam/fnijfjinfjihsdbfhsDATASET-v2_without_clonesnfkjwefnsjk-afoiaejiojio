//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

struct Customer {
    char name[256];
    char address[256];
    int order[10];
    int num_orders;
};

struct Bill {
    int amount;
    char date[10];
};

void print_bill(struct Customer customer, struct Bill bill) {
    printf("Name: %s\n", customer.name);
    printf("Address: %s\n", customer.address);
    printf("Order: ");
    for (int i = 0; i < customer.num_orders; i++) {
        printf("%d ", customer.order[i]);
    }
    printf("\n");
    printf("Amount: $%d\n", bill.amount);
    printf("Date: %s\n", bill.date);
}

int main() {
    struct Customer customer;
    struct Bill bill;

    printf("Enter customer name: ");
    scanf("%s", customer.name);

    printf("Enter customer address: ");
    scanf("%s", customer.address);

    printf("Enter number of orders: ");
    scanf("%d", &customer.num_orders);

    for (int i = 0; i < customer.num_orders; i++) {
        printf("Enter order %d: ", i + 1);
        scanf("%d", &customer.order[i]);
    }

    bill.amount = 0;
    for (int i = 0; i < customer.num_orders; i++) {
        bill.amount += customer.order[i];
    }

    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(bill.date, sizeof(bill.date), "%d-%m-%Y", tm);

    print_bill(customer, bill);

    return 0;
}