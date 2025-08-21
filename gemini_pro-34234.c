//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: Ada Lovelace
// Ada Lovelace's Warehouse Management System

// Constants
#define WAREHOUSE_CAPACITY 1000
#define PRODUCT_COUNT 10

// Data structures
typedef struct {
    char name[50];
    int quantity;
    int price;
} product_t;

typedef struct {
    product_t products[PRODUCT_COUNT];
    int num_products;
} warehouse_t;

// Functions
void add_product(warehouse_t *warehouse, product_t product) {
    warehouse->products[warehouse->num_products] = product;
    warehouse->num_products++;
}

product_t get_product(warehouse_t *warehouse, int index) {
    return warehouse->products[index];
}

void remove_product(warehouse_t *warehouse, int index) {
    warehouse->products[index] = warehouse->products[warehouse->num_products - 1];
    warehouse->num_products--;
}

void print_product(product_t product) {
    printf("Name: %s\n", product.name);
    printf("Quantity: %d\n", product.quantity);
    printf("Price: %d\n", product.price);
}

void print_warehouse(warehouse_t *warehouse) {
    for (int i = 0; i < warehouse->num_products; i++) {
        print_product(warehouse->products[i]);
        printf("\n");
    }
}

// Main function
int main() {
    // Create a warehouse
    warehouse_t warehouse;
    warehouse.num_products = 0;

    // Add some products to the warehouse
    product_t product1 = {"Apple", 10, 100};
    add_product(&warehouse, product1);
    product_t product2 = {"Orange", 5, 50};
    add_product(&warehouse, product2);
    product_t product3 = {"Banana", 15, 25};
    add_product(&warehouse, product3);

    // Print the warehouse
    print_warehouse(&warehouse);

    // Get a product from the warehouse
    product_t product4 = get_product(&warehouse, 1);
    print_product(product4);

    // Remove a product from the warehouse
    remove_product(&warehouse, 2);

    // Print the warehouse again
    print_warehouse(&warehouse);

    return 0;
}