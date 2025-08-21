//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    float amount;
    time_t timestamp;
} order;

order orders[100];
int order_count = 0;

void add_order(int id, char* name, float amount) {
    orders[order_count].id = id;
    strcpy(orders[order_count].name, name);
    orders[order_count].amount = amount;
    time(&orders[order_count].timestamp);
    order_count++;
}

void print_orders() {
    int i;
    for (i = 0; i < order_count; i++) {
        printf("ID: %d\nName: %s\nAmount: %.2f\nTimestamp: %s\n\n", orders[i].id, orders[i].name, orders[i].amount, ctime(&orders[i].timestamp));
    }
}

int main() {
    int choice;
    do {
        printf("\nCafe Billing System\n");
        printf("1. Add order\n2. Print orders\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                int id;
                float amount;
                char name[50];
                printf("Enter ID: ");
                scanf("%d", &id);
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter amount: ");
                scanf("%f", &amount);
                add_order(id, name, amount);
                printf("Order added successfully!\n");
                break;
            case 2:
                print_orders();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        printf("\n");
    } while (choice!= 3);

    return 0;
}