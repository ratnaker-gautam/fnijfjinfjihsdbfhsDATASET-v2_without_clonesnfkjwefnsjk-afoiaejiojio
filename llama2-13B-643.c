//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define DATABASE_SIZE 10000
#define MAX_ITEMS 50

struct item {
    int id;
    char name[20];
    int price;
};

struct customer {
    int id;
    char name[20];
    int age;
    int gender;
    int purchase_history[MAX_ITEMS];
};

void load_database(struct item items[], int count) {
    int i, j;
    for (i = 0; i < count; i++) {
        items[i].id = i;
        sprintf(items[i].name, "Item %d", i);
        items[i].price = i % 2 == 0 ? 10 : 20;
    }
}

void load_customers(struct customer customers[], int count) {
    int i, j;
    for (i = 0; i < count; i++) {
        customers[i].id = i;
        sprintf(customers[i].name, "Customer %d", i);
        customers[i].age = i % 2 == 0 ? 25 : 35;
        customers[i].gender = i % 2 == 0 ? 'M' : 'F';
        for (j = 0; j < MAX_ITEMS; j++) {
            customers[i].purchase_history[j] = j % 2 == 0 ? 10 : 20;
        }
    }
}

void print_database(struct item items[], int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("%d - %s - %d\n", items[i].id, items[i].name, items[i].price);
    }
}

void print_customers(struct customer customers[], int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("%d - %s - %d - %c\n", customers[i].id, customers[i].name, customers[i].age, customers[i].gender);
    }
}

int main() {
    struct item items[DATABASE_SIZE];
    struct customer customers[DATABASE_SIZE];
    int count = 0;

    srand(time(NULL));

    // Load database
    load_database(items, DATABASE_SIZE);

    // Load customers
    load_customers(customers, DATABASE_SIZE);

    // Print database
    print_database(items, count);

    // Print customers
    print_customers(customers, count);

    return 0;
}