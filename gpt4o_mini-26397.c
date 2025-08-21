//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PRODUCTS 10

typedef struct {
    char name[20];
    float sales;
} Product;

void generate_random_sales(Product products[], int count) {
    srand(time(NULL)); // Seed the random number generator
    for (int i = 0; i < count; i++) {
        snprintf(products[i].name, sizeof(products[i].name), "Product_%d", i + 1);
        products[i].sales = (float)(rand() % 1000) + (float)(rand() % 100) / 100; // Random float between 0 and 1000
    }
}

void display_sales(Product products[], int count) {
    printf("\n🎉 Sales Data 🎉\n");
    printf("---------------------\n");
    for (int i = 0; i < count; i++) {
        printf("👕 %s: $%.2f\n", products[i].name, products[i].sales);
    }
}

float calculate_total_sales(Product products[], int count) {
    float total = 0;
    for (int i = 0; i < count; i++) {
        total += products[i].sales;
    }
    return total;
}

float calculate_average_sales(Product products[], int count) {
    float total = calculate_total_sales(products, count);
    return total / count;
}

Product find_top_selling_product(Product products[], int count) {
    Product top_product = products[0];
    for (int i = 1; i < count; i++) {
        if (products[i].sales > top_product.sales) {
            top_product = products[i];
        }
    }
    return top_product;
}

int main() {
    Product products[NUM_PRODUCTS];
    
    generate_random_sales(products, NUM_PRODUCTS);
    display_sales(products, NUM_PRODUCTS);
    
    float total_sales = calculate_total_sales(products, NUM_PRODUCTS);
    float average_sales = calculate_average_sales(products, NUM_PRODUCTS);
    Product top_product = find_top_selling_product(products, NUM_PRODUCTS);
    
    printf("\n🌟 Summary 🌟\n");
    printf("---------------------\n");
    printf("💰 Total Sales: $%.2f\n", total_sales);
    printf("📊 Average Sales per Product: $%.2f\n", average_sales);
    printf("🏆 Top Selling Product: %s with $%.2f\n", top_product.name, top_product.sales);
    
    return 0;
}