//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100

//Structure for a product
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

//Structure for a warehouse
typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int size;
} Warehouse;

//Function to add a product to the warehouse
void addProduct(Warehouse *warehouse, Product product) {
    if (warehouse->size < MAX_WAREHOUSE_SIZE) {
        strcpy(warehouse->products[warehouse->size].name, product.name);
        warehouse->products[warehouse->size].quantity = product.quantity;
        warehouse->products[warehouse->size].price = product.price;
        warehouse->size++;
    } else {
        printf("Warehouse is full!\n");
    }
}

//Function to remove a product from the warehouse
void removeProduct(Warehouse *warehouse, char name[]) {
    int i;
    for (i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->size--;
            while (i < warehouse->size) {
                strcpy(warehouse->products[i].name, warehouse->products[i+1].name);
                warehouse->products[i].quantity = warehouse->products[i+1].quantity;
                warehouse->products[i].price = warehouse->products[i+1].price;
                i++;
            }
            break;
        }
    }
}

//Function to display all products in the warehouse
void displayProducts(Warehouse warehouse) {
    int i;
    for (i = 0; i < warehouse.size; i++) {
        printf("Name: %s\nQuantity: %d\nPrice: $%.2f\n", warehouse.products[i].name, warehouse.products[i].quantity, warehouse.products[i].price);
    }
}

//Main function
int main() {
    Warehouse warehouse;
    warehouse.size = 0;

    //Add some products to the warehouse
    addProduct(&warehouse, (Product) {"Apple", 100, 0.5});
    addProduct(&warehouse, (Product) {"Banana", 50, 0.3});

    //Display all products in the warehouse
    displayProducts(warehouse);

    //Remove a product from the warehouse
    removeProduct(&warehouse, "Banana");

    //Display all products in the warehouse again
    displayProducts(warehouse);

    return 0;
}