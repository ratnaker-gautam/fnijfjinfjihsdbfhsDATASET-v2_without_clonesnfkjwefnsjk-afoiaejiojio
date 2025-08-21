//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char name[100];
    int quantity;
    float price;
} Item;

typedef struct {
    int id;
    char name[100];
    float balance;
} Customer;

void generateRandomCustomer(Customer* customer) {
    srand(time(NULL));
    customer->id = rand() % 1000;
    sprintf(customer->name, "Customer %d", customer->id);
    customer->balance = rand() % 1000;
}

void generateRandomItem(Item* item) {
    srand(time(NULL));
    sprintf(item->name, "Item %d", rand() % 1000);
    item->quantity = rand() % 100;
    item->price = rand() % 1000 / 100.0;
}

void printItem(Item item) {
    printf("Name: %s\n", item.name);
    printf("Quantity: %d\n", item.quantity);
    printf("Price: $%.2f\n", item.price);
}

void printCustomer(Customer customer) {
    printf("ID: %d\n", customer.id);
    printf("Name: %s\n", customer.name);
    printf("Balance: $%.2f\n", customer.balance);
}

int main() {
    Customer customer;
    generateRandomCustomer(&customer);
    printf("Customer:\n");
    printCustomer(customer);

    Item item;
    generateRandomItem(&item);
    printf("\nItem:\n");
    printItem(item);

    return 0;
}