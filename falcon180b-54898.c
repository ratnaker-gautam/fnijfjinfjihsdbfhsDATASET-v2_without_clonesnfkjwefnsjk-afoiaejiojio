//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    float price;
    int quantity;
} item;

typedef struct {
    char name[50];
    float balance;
    item items[MAX_ITEMS];
    int num_items;
} account;

void init_account(account* acc) {
    strcpy(acc->name, "Unnamed Account");
    acc->balance = 0.0;
    acc->num_items = 0;
}

void add_item(item* itm, char* name, float price, int quantity) {
    strcpy(itm->name, name);
    itm->price = price;
    itm->quantity = quantity;
}

void add_item_to_account(account* acc, item itm) {
    if (acc->num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }
    acc->items[acc->num_items++] = itm;
    acc->balance += itm.price * itm.quantity;
}

void remove_item_from_account(account* acc, int index) {
    if (index < 0 || index >= acc->num_items) {
        printf("Error: Invalid item index.\n");
        return;
    }
    acc->balance -= acc->items[index].price * acc->items[index].quantity;
    for (int i = index; i < acc->num_items - 1; i++) {
        acc->items[i] = acc->items[i + 1];
    }
    acc->num_items--;
}

void print_account(account* acc) {
    printf("Account Name: %s\n", acc->name);
    printf("Account Balance: $%.2f\n", acc->balance);
    printf("Items:\n");
    for (int i = 0; i < acc->num_items; i++) {
        printf("%s - $%.2f - %d\n", acc->items[i].name, acc->items[i].price, acc->items[i].quantity);
    }
}

int main() {
    account my_account;
    init_account(&my_account);

    item apple;
    add_item(&apple, "Apple", 0.50, 10);
    add_item_to_account(&my_account, apple);

    item banana;
    add_item(&banana, "Banana", 0.25, 20);
    add_item_to_account(&my_account, banana);

    print_account(&my_account);

    remove_item_from_account(&my_account, 0);
    print_account(&my_account);

    return 0;
}