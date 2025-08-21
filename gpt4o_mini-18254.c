//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LEN 50
#define MAX_DESC_LEN 256

typedef struct {
    int id;
    char name[NAME_LEN];
    char description[MAX_DESC_LEN];
    float price;
} Product;

typedef struct {
    Product products[MAX_RECORDS];
    int count;
} Database;

void initializeDatabase(Database* db) {
    db->count = 0;
    printf("Database initialized.\n");
}

void addProduct(Database* db, const char* name, const char* description, float price) {
    if (db->count >= MAX_RECORDS) {
        printf("Database is full! Cannot add more products.\n");
        return;
    }
    Product newProduct;
    newProduct.id = db->count + 1; // Simple linear ID generation
    strncpy(newProduct.name, name, NAME_LEN);
    strncpy(newProduct.description, description, MAX_DESC_LEN);
    newProduct.price = price;

    db->products[db->count] = newProduct;
    db->count++;
    printf("Product added: %d, %s, %.2f\n", newProduct.id, newProduct.name, newProduct.price);
}

void displayProducts(const Database* db) {
    printf("Current Products in the Database:\n");
    for (int i = 0; i < db->count; i++) {
        printf("ID: %d, Name: %s, Description: %s, Price: %.2f\n",
               db->products[i].id,
               db->products[i].name,
               db->products[i].description,
               db->products[i].price);
    }
}

void deleteProduct(Database* db, int id) {
    if (id <= 0 || id > db->count) {
        printf("Invalid product ID.\n");
        return;
    }
    for (int i = id - 1; i < db->count - 1; i++) {
        db->products[i] = db->products[i + 1];
    }
    db->count--;
    printf("Product ID %d deleted.\n", id);
}

void updateProduct(Database* db, int id, const char* name, const char* description, float price) {
    if (id <= 0 || id > db->count) {
        printf("Invalid product ID.\n");
        return;
    }
    Product* product = &db->products[id - 1]; // Access the product
    if (name != NULL) strncpy(product->name, name, NAME_LEN);
    if (description != NULL) strncpy(product->description, description, MAX_DESC_LEN);
    product->price = price;
    printf("Product ID %d updated.\n", id);
}

void saveDatabase(const Database* db, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    fwrite(db, sizeof(Database), 1, file);
    fclose(file);
    printf("Database saved to %s.\n", filename);
}

void loadDatabase(Database* db, const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Error opening file for reading.\n");
        return;
    }
    fread(db, sizeof(Database), 1, file);
    fclose(file);
    printf("Database loaded from %s with %d products.\n", filename, db->count);
}

void clearDatabase(Database* db) {
    initializeDatabase(db);
    printf("Database cleared.\n");
}

int main() {
    Database db;
    initializeDatabase(&db);

    addProduct(&db, "Product1", "This is a description for Product1", 10.99);
    addProduct(&db, "Product2", "This is a description for Product2", 24.50);
    displayProducts(&db);

    updateProduct(&db, 1, "UpdatedProduct1", "Updated description.", 12.99);
    displayProducts(&db);

    deleteProduct(&db, 2);
    displayProducts(&db);

    saveDatabase(&db, "database.bin");
    clearDatabase(&db);
    loadDatabase(&db, "database.bin");
    displayProducts(&db);

    return 0;
}