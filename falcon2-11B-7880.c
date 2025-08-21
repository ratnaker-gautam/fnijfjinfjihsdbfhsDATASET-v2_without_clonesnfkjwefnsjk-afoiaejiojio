//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char name[100];
    float price;
} Product;

typedef struct {
    int id;
    char name[100];
    int quantity;
} Location;

typedef struct {
    int id;
    char name[100];
    float reorderLevel;
    int leadTime;
} Supplier;

int main() {
    Product products[10] = {
        {1, "Product A", 10.0},
        {2, "Product B", 20.0},
        {3, "Product C", 30.0},
        {4, "Product D", 40.0},
        {5, "Product E", 50.0},
        {6, "Product F", 60.0},
        {7, "Product G", 70.0},
        {8, "Product H", 80.0},
        {9, "Product I", 90.0},
        {10, "Product J", 100.0}
    };

    Location locations[10] = {
        {1, "Location A", 100},
        {2, "Location B", 200},
        {3, "Location C", 300},
        {4, "Location D", 400},
        {5, "Location E", 500},
        {6, "Location F", 600},
        {7, "Location G", 700},
        {8, "Location H", 800},
        {9, "Location I", 900},
        {10, "Location J", 1000}
    };

    Supplier suppliers[10] = {
        {1, "Supplier A", 50.0, 5},
        {2, "Supplier B", 60.0, 10},
        {3, "Supplier C", 70.0, 15},
        {4, "Supplier D", 80.0, 20},
        {5, "Supplier E", 90.0, 25},
        {6, "Supplier F", 100.0, 30},
        {7, "Supplier G", 110.0, 35},
        {8, "Supplier H", 120.0, 40},
        {9, "Supplier I", 130.0, 45},
        {10, "Supplier J", 140.0, 50}
    };

    for (int i = 0; i < 10; i++) {
        printf("Product %d: %s\n", products[i].id, products[i].name);
        printf("Quantity in Location A: %d\n", locations[i].quantity);
        printf("Quantity in Location B: %d\n", locations[i].quantity);
        printf("Quantity in Location C: %d\n", locations[i].quantity);
        printf("Quantity in Location D: %d\n", locations[i].quantity);
        printf("Quantity in Location E: %d\n", locations[i].quantity);
        printf("Quantity in Location F: %d\n", locations[i].quantity);
        printf("Quantity in Location G: %d\n", locations[i].quantity);
        printf("Quantity in Location H: %d\n", locations[i].quantity);
        printf("Quantity in Location I: %d\n", locations[i].quantity);
        printf("Quantity in Location J: %d\n", locations[i].quantity);

        printf("Supplier %d: %s\n", suppliers[i].id, suppliers[i].name);
        printf("Reorder Level: %f\n", suppliers[i].reorderLevel);
        printf("Lead Time: %d\n", suppliers[i].leadTime);

        printf("\n");
    }

    return 0;
}