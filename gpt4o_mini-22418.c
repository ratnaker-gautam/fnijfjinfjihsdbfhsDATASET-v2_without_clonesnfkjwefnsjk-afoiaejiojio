//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CATEGORY_LENGTH 30

typedef struct {
    char name[50];
    char category[MAX_CATEGORY_LENGTH];
    float price;
} Product;

void initializeProducts(Product products[], int *count);
void displayProducts(const Product products[], int count);
void countCategories(const Product products[], int count, int categoryCount[], char categories[][MAX_CATEGORY_LENGTH]);
void displayCategoryCounts(const int categoryCount[], char categories[][MAX_CATEGORY_LENGTH], int uniqueCategories);

int main() {
    Product products[MAX_PRODUCTS];
    int productCount = 0;

    // Initialize product data
    initializeProducts(products, &productCount);

    // Display products
    printf("Product List:\n");
    displayProducts(products, productCount);

    // Count product categories
    int categoryCount[5] = {0}; // Assuming we will not have more than 5 unique categories
    char categories[5][MAX_CATEGORY_LENGTH] = {"Electronics", "Groceries", "Clothing", "Books", "Home & Garden"};
    countCategories(products, productCount, categoryCount, categories);

    // Display counts of each category
    printf("\nCategory Counts:\n");
    displayCategoryCounts(categoryCount, categories, 5);

    return 0;
}

void initializeProducts(Product products[], int *count) {
    strcpy(products[0].name, "Smartphone");
    strcpy(products[0].category, "Electronics");
    products[0].price = 699.99;
    
    strcpy(products[1].name, "Laptop");
    strcpy(products[1].category, "Electronics");
    products[1].price = 999.99;

    strcpy(products[2].name, "Banana");
    strcpy(products[2].category, "Groceries");
    products[2].price = 0.99;

    strcpy(products[3].name, "Shirt");
    strcpy(products[3].category, "Clothing");
    products[3].price = 19.99;

    strcpy(products[4].name, "Fiction Novel");
    strcpy(products[4].category, "Books");
    products[4].price = 15.99;

    strcpy(products[5].name, "Gardening Shovel");
    strcpy(products[5].category, "Home & Garden");
    products[5].price = 29.99;

    *count = 6; // Total number of products initialized
}

void displayProducts(const Product products[], int count) {
    for (int i = 0; i < count; i++) {
        printf("%s | %s | $%.2f\n", products[i].name, products[i].category, products[i].price);
    }
}

void countCategories(const Product products[], int count, int categoryCount[], char categories[][MAX_CATEGORY_LENGTH]) {
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < 5; j++) {
            if (strcmp(products[i].category, categories[j]) == 0) {
                categoryCount[j]++;
            }
        }
    }
}

void displayCategoryCounts(const int categoryCount[], char categories[][MAX_CATEGORY_LENGTH], int uniqueCategories) {
    for (int i = 0; i < uniqueCategories; i++) {
        printf("%s: %d\n", categories[i], categoryCount[i]);
    }
}