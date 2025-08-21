//Falcon-180B DATASET v1.0 Category: Data mining ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 1000
#define MAX_RULES 100
#define MAX_RULE_LENGTH 10

typedef struct item {
    int id;
    int category;
    char name[100];
    float price;
} Item;

typedef struct rule {
    int length;
    int item_ids[MAX_RULE_LENGTH];
    float support;
    float confidence;
} Rule;

Item items[MAX_ITEMS];
Rule rules[MAX_RULES];

int num_items = 0;
int num_rules = 0;

void generate_items() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].id = i + 1;
        items[i].category = rand() % 5 + 1;
        sprintf(items[i].name, "Item %d", items[i].id);
        items[i].price = rand() % 100 + 1;
        num_items++;
    }
}

void generate_rules() {
    for (int i = 0; i < MAX_RULES; i++) {
        rules[i].length = rand() % MAX_RULE_LENGTH + 1;
        for (int j = 0; j < rules[i].length; j++) {
            rules[i].item_ids[j] = rand() % MAX_ITEMS + 1;
        }
        rules[i].support = rand() % 100 + 1;
        rules[i].confidence = rand() % 100 + 1;
        num_rules++;
    }
}

void print_items() {
    for (int i = 0; i < num_items; i++) {
        printf("%d: %s - $%.2f (Category %d)\n", items[i].id, items[i].name, items[i].price, items[i].category);
    }
}

void print_rules() {
    for (int i = 0; i < num_rules; i++) {
        printf("Rule %d: ", i + 1);
        for (int j = 0; j < rules[i].length; j++) {
            printf("%d ", rules[i].item_ids[j]);
        }
        printf("-> %.2f%% support, %.2f%% confidence\n", rules[i].support, rules[i].confidence);
    }
}

int main() {
    generate_items();
    generate_rules();

    print_items();
    print_rules();

    return 0;
}