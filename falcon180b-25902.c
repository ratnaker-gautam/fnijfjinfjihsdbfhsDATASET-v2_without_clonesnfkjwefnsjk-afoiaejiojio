//Falcon-180B DATASET v1.0 Category: Data mining ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 1000
#define MAX_TRANSACTIONS 10000
#define MAX_RULES 1000

typedef struct {
    int id;
    char name[50];
    int category;
    float price;
} item_t;

typedef struct {
    int transaction_id;
    int num_items;
    item_t items[MAX_ITEMS];
} transaction_t;

typedef struct {
    int antecedent[MAX_ITEMS];
    int consequent;
    float confidence;
    float support;
} rule_t;

void generate_random_items(item_t items[]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].id = i;
        items[i].category = rand() % 10;
        items[i].price = rand() % 100;
        sprintf(items[i].name, "Item %d", i);
    }
}

void generate_random_transactions(transaction_t transactions[], int num_transactions) {
    srand(time(NULL));
    for (int i = 0; i < num_transactions; i++) {
        transactions[i].transaction_id = i;
        transactions[i].num_items = rand() % 10;
        for (int j = 0; j < transactions[i].num_items; j++) {
            transactions[i].items[j].id = rand() % MAX_ITEMS;
        }
    }
}

void generate_random_rules(rule_t rules[], int num_rules) {
    srand(time(NULL));
    for (int i = 0; i < num_rules; i++) {
        rules[i].antecedent[0] = rand() % MAX_ITEMS;
        rules[i].antecedent[1] = rand() % MAX_ITEMS;
        rules[i].consequent = rand() % MAX_ITEMS;
        rules[i].confidence = rand() % 100;
        rules[i].support = rand() % 100;
    }
}

int main() {
    item_t items[MAX_ITEMS];
    generate_random_items(items);

    transaction_t transactions[MAX_TRANSACTIONS];
    int num_transactions = rand() % MAX_TRANSACTIONS;
    generate_random_transactions(transactions, num_transactions);

    rule_t rules[MAX_RULES];
    int num_rules = rand() % MAX_RULES;
    generate_random_rules(rules, num_rules);

    return 0;
}