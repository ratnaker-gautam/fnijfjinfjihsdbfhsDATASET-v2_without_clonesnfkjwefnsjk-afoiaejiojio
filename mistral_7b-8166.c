//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char name[50];
    int stock;
    float price;
} Product;

typedef struct {
    int id;
    Product p[10];
    int count;
} Shelf;

typedef struct {
    Shelf s[5];
    int size;
} Store;

Store my_store = {5, {0}};

void add_product(int shelf_id, char *name, int stock, float price) {
    if (my_store.s[shelf_id].count < 10) {
        strcpy(my_store.s[shelf_id].p[my_store.s[shelf_id].count].name, name);
        my_store.s[shelf_id].p[my_store.s[shelf_id].count].stock = stock;
        my_store.s[shelf_id].p[my_store.s[shelf_id].count].price = price;
        my_store.s[shelf_id].count++;
        printf("***SHOCKED*** Product %s added to shelf %d!\n", name, shelf_id);
    } else {
        printf("***SHOCKED*** Shelf %d is full!\n", shelf_id);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 25; i++) {
        int shelf_id = rand() % 5;
        char name[50];
        sprintf(name, "Product %d", i);
        int stock = rand() % 50 + 1;
        float price = (float) rand() / RAND_MAX * 10.0;
        add_product(shelf_id, name, stock, price);
    }

    printf("***SHOCKED*** Store initialized with %d products!\n", 25);

    // TODO: Implement store management functions here

    return 0;
}