//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[50];
    int quantity;
    float price;
} item;

typedef struct {
    int num_items;
    item items[100];
} order;

typedef struct {
    int table_num;
    order orders[100];
    float total;
} table;

void add_item(table *t, int table_num, item i) {
    int index = t->orders[table_num].num_items++;
    t->orders[table_num].items[index] = i;
}

float calc_total(table *t, int table_num) {
    float total = 0;
    for (int i = 0; i < t->orders[table_num].num_items; i++) {
        total += t->orders[table_num].items[i].quantity * t->orders[table_num].items[i].price;
    }
    return total;
}

void print_bill(table *t, int table_num) {
    printf("Table %d\n", t->table_num);
    for (int i = 0; i < t->orders[table_num].num_items; i++) {
        printf("%s x%d @ %.2f = %.2f\n", 
            t->orders[table_num].items[i].name, 
            t->orders[table_num].items[i].quantity, 
            t->orders[table_num].items[i].price, 
            t->orders[table_num].items[i].quantity * t->orders[table_num].items[i].price);
    }
    printf("Total: %.2f\n", t->total);
}

int main() {
    table t;
    t.table_num = 1;
    t.total = 0;
    
    item i1 = {"Coffee", 1, 2.50};
    add_item(&t, 1, i1);
    
    item i2 = {"Tea", 2, 1.50};
    add_item(&t, 1, i2);
    
    t.total = calc_total(&t, 1);
    
    print_bill(&t, 1);
    
    return 0;
}