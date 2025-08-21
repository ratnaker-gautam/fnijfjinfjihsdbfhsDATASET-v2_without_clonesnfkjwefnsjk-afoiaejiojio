//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 50
#define MAX_NAME 30

typedef struct {
    char name[MAX_NAME];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Menu;

typedef struct {
    char name[MAX_NAME];
    int quantity[MAX_ITEMS];
} Order;

void initMenu(Menu *m) {
    m->itemCount = 0;
    /* cryptic initialization */
    strcpy(m->items[m->itemCount].name, "Espresso");
    m->items[m->itemCount++].price = 2.5;
    strcpy(m->items[m->itemCount].name, "Cappuccino");
    m->items[m->itemCount++].price = 3.0;
    strcpy(m->items[m->itemCount].name, "Latte");
    m->items[m->itemCount++].price = 3.5;
    strcpy(m->items[m->itemCount].name, "Tea");
    m->items[m->itemCount++].price = 1.5;
    strcpy(m->items[m->itemCount].name, "Sandwich");
    m->items[m->itemCount++].price = 5.0;
    strcpy(m->items[m->itemCount].name, "Cake");
    m->items[m->itemCount++].price = 2.0;
}

void printMenu(Menu *m) {
    printf("=== Cafe Menu ===\n");
    for (int i = 0; i < m->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, m->items[i].name, m->items[i].price);
    }
    printf("==================\n");
}

float calculateTotal(Order *o, Menu *m) {
    float total = 0.0;
    for (int i = 0; i < m->itemCount; i++) {
        total += m->items[i].price * o->quantity[i];
    }
    return total;
}

void takeOrder(Menu *m, Order *o) {
    printf("Enter your name: ");
    scanf("%s", o->name);
    for (int i = 0; i < m->itemCount; i++) {
        printf("How many %s? ", m->items[i].name);
        scanf("%d", &o->quantity[i]);
    }
}

void printBill(Order *o, Menu *m) {
    float total = calculateTotal(o, m);
    printf("\n=== Bill for %s ===\n", o->name);
    for (int i = 0; i < m->itemCount; i++) {
        if (o->quantity[i] > 0) {
            printf("%s x %d - $%.2f\n", m->items[i].name, o->quantity[i], m->items[i].price * o->quantity[i]);
        }
    }
    printf("====================\nTotal: $%.2f\n", total);
}

int main() {
    Menu cafeMenu;
    Order customerOrder;
    
    initMenu(&cafeMenu);
    printMenu(&cafeMenu);
    
    takeOrder(&cafeMenu, &customerOrder);
    
    printBill(&customerOrder, &cafeMenu);
    
    return 0;
}