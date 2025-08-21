//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int id;
    char name[50];
    float price;
} Product;

typedef struct {
    int id;
    char name[50];
    float quantity;
} Location;

typedef struct {
    int id;
    char name[50];
    float quantity;
} Order;

typedef struct {
    int product_id;
    int location_id;
} Transfer;

int main() {
    srand(time(NULL));

    Product products[10];
    Location locations[10];
    Order orders[10];
    Transfer transfers[10];

    for (int i = 0; i < 10; i++) {
        products[i].id = rand() % 1000;
        sprintf(products[i].name, "Product %d", products[i].id);
        products[i].price = rand() % 1000 + 1;
        locations[i].id = rand() % 1000;
        sprintf(locations[i].name, "Location %d", locations[i].id);
        locations[i].quantity = rand() % 1000 + 1;
        orders[i].id = rand() % 1000;
        sprintf(orders[i].name, "Order %d", orders[i].id);
        orders[i].quantity = rand() % 1000 + 1;
        transfers[i].product_id = rand() % 1000;
        transfers[i].location_id = rand() % 1000;
    }

    // Your Warehouse Management System logic goes here

    return 0;
}