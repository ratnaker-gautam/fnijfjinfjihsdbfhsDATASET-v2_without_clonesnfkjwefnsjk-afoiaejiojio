//Falcon-180B DATASET v1.0 Category: Data mining ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_TRANSACTIONS 1000
#define MAX_CATEGORIES 10

typedef struct {
    char name[50];
    int price;
    int category;
} Item;

typedef struct {
    int numItems;
    Item items[MAX_ITEMS];
} ShoppingCart;

void generateRandomItem(Item *item) {
    sprintf(item->name, "Item %d", rand() % MAX_ITEMS);
    item->price = rand() % 100;
    item->category = rand() % MAX_CATEGORIES;
}

void printItem(Item item) {
    printf("Name: %s\n", item.name);
    printf("Price: $%d\n", item.price);
    printf("Category: %d\n", item.category);
}

int compareItems(const void *a, const void *b) {
    const Item *itemA = (const Item *)a;
    const Item *itemB = (const Item *)b;

    if (itemA->price < itemB->price) {
        return -1;
    } else if (itemA->price > itemB->price) {
        return 1;
    } else {
        return 0;
    }
}

void sortItemsByPrice(Item items[], int numItems) {
    qsort(items, numItems, sizeof(Item), compareItems);
}

void generateRandomShoppingCart(ShoppingCart *cart) {
    srand(time(NULL));

    for (int i = 0; i < MAX_ITEMS; i++) {
        Item item;
        generateRandomItem(&item);
        cart->items[i] = item;
    }

    cart->numItems = MAX_ITEMS;
}

void printShoppingCart(ShoppingCart cart) {
    printf("Shopping Cart:\n");

    for (int i = 0; i < cart.numItems; i++) {
        printItem(cart.items[i]);
    }
}

int main() {
    ShoppingCart cart;
    generateRandomShoppingCart(&cart);
    printShoppingCart(cart);

    return 0;
}