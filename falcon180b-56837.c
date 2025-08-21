//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CATEGORIES 10
#define MAX_BUDGET 100

typedef struct {
    char name[50];
    float amount;
    int category;
} item;

typedef struct {
    char name[50];
    int num_items;
    item items[MAX_ITEMS];
} category;

typedef struct {
    char name[50];
    int num_categories;
    category categories[MAX_CATEGORIES];
} budget;

void generate_random_string(char *str, int len) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    for (int i = 0; i < len; ++i) {
        str[i] = charset[rand() % strlen(charset)];
    }
    str[len] = '\0';
}

void print_item(item i) {
    printf("%s - $%.2f (Category: %d)\n", i.name, i.amount, i.category);
}

void print_category(category c) {
    printf("Category: %s\n", c.name);
    for (int i = 0; i < c.num_items; ++i) {
        print_item(c.items[i]);
    }
}

void print_budget(budget b) {
    for (int i = 0; i < b.num_categories; ++i) {
        print_category(b.categories[i]);
    }
}

int main() {
    srand(time(NULL));

    budget b;
    b.num_categories = rand() % MAX_CATEGORIES + 1;
    for (int i = 0; i < b.num_categories; ++i) {
        generate_random_string(b.categories[i].name, rand() % 10 + 1);
        b.categories[i].num_items = rand() % MAX_ITEMS + 1;
        for (int j = 0; j < b.categories[i].num_items; ++j) {
            generate_random_string(b.categories[i].items[j].name, rand() % 10 + 1);
            b.categories[i].items[j].amount = rand() % MAX_BUDGET + 1;
            b.categories[i].items[j].category = i;
        }
    }

    print_budget(b);

    return 0;
}