//Falcon-180B DATASET v1.0 Category: Data mining ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ITEMS 1000
#define MAX_CATEGORIES 10
#define MAX_TRANSACTIONS 10000

typedef struct {
    char name[50];
    int category;
    double price;
} item;

typedef struct {
    int num_items;
    item items[MAX_ITEMS];
} category;

typedef struct {
    int num_categories;
    category categories[MAX_CATEGORIES];
} market;

void generate_random_item(item* item) {
    item->category = rand() % MAX_CATEGORIES;
    sprintf(item->name, "Item %d", rand() % MAX_ITEMS);
    item->price = rand() % 100;
}

void generate_random_category(category* category) {
    category->num_items = rand() % MAX_ITEMS;
    for (int i = 0; i < category->num_items; i++) {
        generate_random_item(&category->items[i]);
    }
}

void generate_random_market(market* market) {
    market->num_categories = rand() % MAX_CATEGORIES;
    for (int i = 0; i < market->num_categories; i++) {
        generate_random_category(&market->categories[i]);
    }
}

void print_item(item* item) {
    printf("Name: %s\n", item->name);
    printf("Category: %d\n", item->category);
    printf("Price: $%.2f\n\n", item->price);
}

void print_category(category* category) {
    printf("Category: %s\n", category->items[0].name);
    printf("Items:\n");
    for (int i = 0; i < category->num_items; i++) {
        print_item(&category->items[i]);
    }
}

void print_market(market* market) {
    printf("Market:\n");
    for (int i = 0; i < market->num_categories; i++) {
        print_category(&market->categories[i]);
    }
}

int main(int argc, char* argv[]) {
    srand(time(NULL));

    market market;
    generate_random_market(&market);

    print_market(&market);

    return 0;
}