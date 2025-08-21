//Falcon-180B DATASET v1.0 Category: Data mining ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_ITEMS 1000
#define MAX_CATEGORIES 100
#define MAX_TRANSACTIONS 100000

typedef struct {
    int item_id;
    char *item_name;
    int category_id;
    char *category_name;
    int quantity;
    double price;
} transaction;

typedef struct {
    int category_id;
    char *category_name;
    int num_transactions;
    double total_revenue;
} category;

void generate_random_transactions(transaction *transactions, int num_transactions) {
    for (int i = 0; i < num_transactions; i++) {
        transactions[i].item_id = rand() % MAX_ITEMS;
        transactions[i].item_name = malloc(100 * sizeof(char));
        sprintf(transactions[i].item_name, "Item %d", transactions[i].item_id);

        transactions[i].category_id = rand() % MAX_CATEGORIES;
        transactions[i].category_name = malloc(100 * sizeof(char));
        sprintf(transactions[i].category_name, "Category %d", transactions[i].category_id);

        transactions[i].quantity = rand() % 10;
        transactions[i].price = rand() % 1000;
    }
}

void generate_random_categories(category *categories, int num_categories) {
    for (int i = 0; i < num_categories; i++) {
        categories[i].category_id = rand() % MAX_CATEGORIES;
        categories[i].category_name = malloc(100 * sizeof(char));
        sprintf(categories[i].category_name, "Category %d", categories[i].category_id);

        categories[i].num_transactions = 0;
        categories[i].total_revenue = 0;
    }
}

void calculate_category_revenue(transaction *transactions, category *categories, int num_transactions, int num_categories) {
    for (int i = 0; i < num_transactions; i++) {
        int category_id = transactions[i].category_id;
        categories[category_id].num_transactions++;
        categories[category_id].total_revenue += transactions[i].price * transactions[i].quantity;
    }
}

void print_category_revenue(category *categories, int num_categories) {
    for (int i = 0; i < num_categories; i++) {
        printf("Category %s: %d transactions, $%.2f revenue\n", categories[i].category_name, categories[i].num_transactions, categories[i].total_revenue);
    }
}

int main() {
    srand(time(NULL));

    transaction transactions[MAX_TRANSACTIONS];
    category categories[MAX_CATEGORIES];

    int num_transactions = rand() % MAX_TRANSACTIONS;
    generate_random_transactions(transactions, num_transactions);

    int num_categories = rand() % MAX_CATEGORIES;
    generate_random_categories(categories, num_categories);

    calculate_category_revenue(transactions, categories, num_transactions, num_categories);

    print_category_revenue(categories, num_categories);

    return 0;
}