//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PRODUCTS 5
#define NUM_DAYS 7
#define MAX_SALES 50

typedef struct {
    char name[20];
    int sales[NUM_DAYS];
    int totalSales;
} Product;

void generateSalesData(Product *products) {
    const char *productNames[NUM_PRODUCTS] = {"Widget", "Gadget", "Gizmo", "Doodad", "Thingamajig"};
    for(int i = 0; i < NUM_PRODUCTS; i++) {
        strncpy(products[i].name, productNames[i], sizeof(products[i].name));
        products[i].totalSales = 0;
        for(int j = 0; j < NUM_DAYS; j++) {
            products[i].sales[j] = rand() % (MAX_SALES + 1);
            products[i].totalSales += products[i].sales[j];
        }
    }
}

void printSalesData(Product *products) {
    printf("Sales Data Report:\n");
    printf("%-15s", "Product");
    for(int j = 0; j < NUM_DAYS; j++) {
        printf("Day %d\t", j + 1);
    }
    printf("Total Sales\n");
    printf("-----------------------------------------------------------\n");
    
    for(int i = 0; i < NUM_PRODUCTS; i++) {
        printf("%-15s", products[i].name);
        for(int j = 0; j < NUM_DAYS; j++) {
            printf("%d\t", products[i].sales[j]);
        }
        printf("%d\n", products[i].totalSales);
    }
}

void findBestSellingProduct(Product *products) {
    int maxSales = 0;
    char bestSeller[20];

    for(int i = 0; i < NUM_PRODUCTS; i++) {
        if(products[i].totalSales > maxSales) {
            maxSales = products[i].totalSales;
            strncpy(bestSeller, products[i].name, sizeof(bestSeller));
        }
    }

    printf("Best Selling Product: %s with %d sales\n", bestSeller, maxSales);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Product products[NUM_PRODUCTS];

    generateSalesData(products);
    printSalesData(products);
    findBestSellingProduct(products);

    return 0;
}