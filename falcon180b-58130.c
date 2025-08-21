//Falcon-180B DATASET v1.0 Category: Data mining ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_ITEMS 10000
#define MAX_TRANSACTIONS 10000
#define MAX_CATEGORIES 100

typedef struct {
    int id;
    char name[50];
    float price;
    int category;
} item;

typedef struct {
    int id;
    int num_items;
    item items[10];
} transaction;

typedef struct {
    int id;
    char name[50];
} category;

item items[MAX_ITEMS];
transaction transactions[MAX_TRANSACTIONS];
category categories[MAX_CATEGORIES];

int num_items = 0;
int num_transactions = 0;
int num_categories = 0;

void generate_random_data() {
    srand(time(NULL));

    for (int i = 0; i < num_categories; i++) {
        categories[i].id = i;
        categories[i].name[0] = '\0';
    }

    for (int i = 0; i < num_items; i++) {
        items[i].id = i;
        items[i].name[0] = '\0';
        items[i].price = rand() % 100;
        items[i].category = rand() % num_categories;
    }

    for (int i = 0; i < num_transactions; i++) {
        transactions[i].id = i;
        transactions[i].num_items = rand() % 10;

        for (int j = 0; j < transactions[i].num_items; j++) {
            transactions[i].items[j].id = rand() % num_items;
        }
    }
}

void print_item(item item) {
    printf("ID: %d\n", item.id);
    printf("Name: %s\n", item.name);
    printf("Price: $%.2f\n", item.price);
    printf("Category: %s\n", categories[item.category].name);
}

void print_transaction(transaction transaction) {
    printf("ID: %d\n", transaction.id);
    printf("Number of Items: %d\n", transaction.num_items);

    for (int i = 0; i < transaction.num_items; i++) {
        print_item(transactions[i].items[i]);
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Generate random data
    num_items = 100;
    num_transactions = 1000;
    num_categories = 10;

    generate_random_data();

    // Print some sample transactions
    for (int i = 0; i < 10; i++) {
        print_transaction(transactions[i]);
    }

    return 0;
}